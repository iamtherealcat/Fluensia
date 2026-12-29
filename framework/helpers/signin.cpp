#include "../headers/signin.hpp"
#include "../headers/games.hpp"
#include "../headers/pane.hpp"
#include "../headers/posters.hpp"

namespace fluensia {
namespace {
constexpr int shortest = 12, longest = 24;      // characters of a key
constexpr float taking = 43 / 60.f, refusing = 38 / 60.f;      // seconds until the answer: the key is right, or it is not
constexpr float turnAfter = 244 / 60.f;         // seconds between two steps of the posters
constexpr Way refuse{.2f, ease::cssOut};
constexpr ImU32 caret = hex(0x0a7aff);

// the caret stays for a while after a key, then it fades out and in again and again
float Blink(float t) {
    constexpr float stays = .66f, period = .945f, fade = .117f, off = .24f;
    if (t < stays) return 1;
    t = std::fmod(t - stays, period);
    return t < fade ? 1 - t / fade : unit((t - fade - off) / fade);
}
} // namespace

void SignIn::Reset() { key.clear(), busy = -1, refused = accepted = passed = false, still = 0, typed = 0; }
void SignIn::Command(const std::vector<std::string>& words) {
    if (words.size() < 2) return;
    if (words[0] == "posters") front = std::atoi(words[1].c_str()), rest = still = 0;       // this one in the middle, the clocks start
    if (words[0] == "key") key = words[1], typed = int(key.size());
    if (words[0] == "caret") still = float(std::atof(words[1].c_str()));
}
void SignIn::Draw(const Canvas& stage) {
    const Canvas c = stage.In("signin");
    DeepPane(c.Fade(plate), {8, 8, 396, 684}, 20);
    Sky(c, {408, 8, 584, 684}, 20, 1.25f);
    Posters(c);
    Form(c);
}

// ---------------------------------------------------------------- the key
void SignIn::Form(const Canvas& c) {
    Icon(c, 153.42f, 47.93f, lnc::logoMark, ink::t1, 23.64f);
    Icon(c, 217.04f, 47.49f, lnc::logoWord, ink::t1, 95.07f);
    Line(c, 205.6f, 171.33f, "Привет!", ink::t1, type::bold30, .5f);
    Line(c, 206, 207.37f, "Введи ключ Fluensia — и выбирай,", ink::t2, type::text14, .5f);
    Line(c, 206, 228.35f, "в какую игру загрузить меню.", ink::t2, type::text14, .5f);

    const bool waits = busy >= 0;
    const bool right = int(key.size()) >= shortest;
    if (waits && (busy += c.ctx->dt) >= (right ? taking : refusing) - 1e-4f) busy = -1, accepted = passed = right, refused = !right;
    const float wrong = c.Go(c.Id("refused"), refused, look.motion ? refuse : Way{0, ease::cssOut});

    const Box field{76, 268.5f, 260, 40};
    Plate(c, field, 12);
    if (wrong > 0) c.Frame(field, alpha(ink::error, .72f * wrong), 12, 1);
    // the button at the right end is asked before the field, so that it gets the click, and drawn after it
    const Box paste{262, 274, 66, 29}, clear = Box::Around({315.89f, 288.5f}, 28, 28);
    const Canvas end = c.Dead(waits);
    bool changed = false;
    if (!key.empty()) {
        if (end.Click(c.Id("clear"), clear)) key.clear(), changed = true;
    } else if (end.Click(c.Id("paste"), paste)) {
        if (const char* text = ImGui::GetClipboardText()) for (const char* s = text; *s && int(key.size()) < longest; s++) if (*s > ' ') key += *s;
        if (key.empty()) ShowToast(*c.ctx, "Буфер обмена пуст", &lnc::copy);
        changed = true;
    }
    if (changed) typed = int(key.size());
    // the field always has the keyboard while this page is there
    const ImGuiID id = c.Id("key");
    ImGui::PushID(int(id));
    const ImGuiID own = ImGui::GetID("##field");
    ImGui::PopID();
    if (changed) { if (ImGui::GetActiveID() == own) ImGui::ClearActiveID(); }
    else if (c.live && !passed && ImGui::GetActiveID() == 0) ImGui::SetKeyboardFocusHere();
    const Box line{87.9f, 268.5f, 206, 40};
    if (key.empty()) {
        Line(c, 87.8f, 293.5f, "XXXX XXXX XXXX XXXX", ink::t2, type::mono13);
        for (const int gap : {4, 9, 14}) c.Fill({88 + 8.03f * float(gap), 288.5f, 7.3f, 1.4f}, ink::t2);
    }
    changed |= c.Field(id, line, key, "", ink::t1, 0, type::mono13semi, ImGuiInputTextFlags_CharsNoBlank | (waits ? ImGuiInputTextFlags_ReadOnly : 0), longest);
    if (auto* state = ImGui::GetInputTextState(own); state && ImGui::GetActiveID() == own) {
        if (state->GetCursorPos() != typed) typed = state->GetCursorPos(), still = 0;
        state->CursorAnim = 1;                  // its own caret stays hidden
    }
    if (changed) refused = false, still = 0;
    still += c.ctx->dt;
    c.Fill({line.x + 8.03f * float(typed) - .95f, 280, 2.05f, 16}, alpha(caret, Blink(still)), 1);

    if (key.empty()) Line(c, 269.94f, 292.84f, "Вставить", mix(ink::t1, white, c.Go(c.Id("paste lit"), end.Hot(paste), {.13f, ease::cssOut})), type::semi12);
    else Icon(c, 315.89f, 288.5f, lnc::clear, ink::w(lerp(.58f, .9f, c.Go(c.Id("clear lit"), end.Hot(clear), {.13f, ease::cssOut}))), 16);

    const auto remark = [&](const Canvas& q, const Shape& icon, std::string_view text, ImU32 color) {
        Icon(q, 95, 324.53f, icon, color, 14);
        Line(q, 109.68f, 328.86f, text, color, type::text12);
    };
    if (wrong < 1) remark(c.Fade(1 - wrong), lnc::monitor, "Ключ привяжется к этому Mac", ink::t3);
    if (wrong > 0) remark(c.Fade(wrong), lnc::warning, "Ключ не подошёл. Проверь символы.", ink::error);

    // asked before the button is drawn, so that all of it answers at once
    const Box button{76, 344.5f, 260, 40};
    if (!key.empty() && busy < 0 && !passed) {
        const bool enter = c.live && (ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false));
        if (c.Click(c.Id("enter"), button) || enter) busy = 0, refused = false;
    }
    const bool looks = waits || busy >= 0;
    Capsule(c, c.Id("enter"), button, looks || passed ? "Проверяем…" : "Войти", nullptr, Tone::Accent, !key.empty(), passed ? 1.f : looks ? unit((busy - 1 / 60.f) * 60 / 36) : -1.f);

    c.Fill({76, 410.5f, 108.5f, 1}, ink::w(.06f)), c.Fill({228, 410.5f, 108, 1}, ink::w(.06f));
    Line(c, 205.7f, 413.95f, "или", ink::t3, type::text105, .5f);
    const struct { const Shape* icon; const char *name, *answer; const Shape* sign; } links[]{
        {&lnc::card, "Купить ключ", "Оплата скоро появится", &lnc::card},
        {&lnc::chatQuestion, "Поддержка", "Поддержка скоро появится", &lnc::clock},
        {&lnc::community, "Discord", "Discord скоро появится", &lnc::community}};
    for (int i = 0; i < 3; i++) {
        const Box b{76, 436.5f + 48 * float(i), 260, 40};
        const float lit = c.Go(c.Id("link lit", i), c.Hot(b), {.13f, ease::cssOut});
        c.Fill(b, ink::w(.06f + .03f * lit), 12);
        Icon(c, 97, b.y + 20, *links[i].icon, ink::t1, 18);
        Line(c, 117.9f, b.y + 25.35f, links[i].name, ink::t1, type::text14);
        Icon(c, 316.9f, b.y + 19.9f, lnc::externalLink, ink::w(lerp(.35f, .6f, lit)), 14);
        if (c.Click(c.Id("link", i), b)) ShowToast(*c.ctx, links[i].answer, links[i].sign);
    }
    Line(c, 27.93f, 668.35f, "Условия", ink::t2, type::text12);
    Line(c, 205.75f, 668, "v1.0.0", ink::t3, type::mono11, .5f);
    Line(c, 383.7f, 668.35f, "Приватность", ink::t2, type::text12, 1);
    if (c.Click(c.Id("terms"), {18, 650, 68, 28})) ShowToast(*c.ctx, "Условия скоро появятся", &lnc::fileText);
    if (c.Click(c.Id("privacy"), {298, 650, 96, 28})) ShowToast(*c.ctx, "Политика скоро появится", &lnc::shield);
}

// ---------------------------------------------------------------- the posters
// Away from the middle a poster is smaller, turned, lower and darker, and its label is gone
void SignIn::Card(const Canvas& c, int game, float away) {
    const float far_ = std::abs(away), label = 1 - 2.2f * far_;
    const GameInfo& g = games[game];
    const Canvas q = c.Moving(far_ > 0);
    const Box b{550, 108.75f, 300, 449.5f};
    const float size = 1 - .1f * far_, turn = 6.01f * away * pi / 180, u = std::cos(turn), v = std::sin(turn);
    const ImVec2 middle{700 + 320 * away, 333.5f + 24.1f * away * away};
    if (const auto picture = Poster(game); picture && c.ctx->gpu) {
        const float w = b.w * size, h = b.h * size, wide = w * u + h * std::abs(v) + 2, high = w * std::abs(v) + h * u + 2;
        Quad card = q.Make(Box::Around(middle, wide, high), 0, c.ctx->gpu->Shader("launcher.poster"));
        card.texture[0] = picture;
        card.Set(0, wide / 2 * c.z, high / 2 * c.z, w * c.z, h * c.z).Set(1, u, v, 20 * size * c.z, 1 - .3f * std::min(far_, 1.f));
        c.Effect(card);
    }
    // the label is drawn upright and then brought there, corner by corner
    const int first = c.dl->VtxBuffer.Size;
    if (label > 0) {
        const Canvas l = q.Fade(label);
        l.Fill({554, 488, 292, 66.25f}, ink::solid, 16);
        Line(l, 565.87f, 515.85f, g.name, ink::t1, type::bold15);
        const float x = 565.92f + Line(l, 565.92f, 537.86f, g.genre, ink::t2, type::text12);
        l.Fill({x + 8.4f, 528, 1, 11}, ink::w(.2f));
        Line(l, x + 17.2f, 537.86f, g.state, ink::t2, type::text12);
        const std::string version = "v" + std::string(g.version);
        if (g.version[0] >= '0' && g.version[0] <= '9') {
            Chip(l, 833.6f - l.Width(version, type::semi11) - 16, 511.1f, version);
        }
    }
    if (far_ == 0) return;
    const ImVec2 from = c.P(b.Center()), to = c.P(middle);
    for (int i = first; i < c.dl->VtxBuffer.Size; i++) {
        ImVec2& p = c.dl->VtxBuffer[i].pos;
        const float x = p.x - from.x, y = p.y - from.y;
        p = {to.x + (x * u - y * v) * size, to.y + (x * v + y * u) * size};
    }
}
void SignIn::Posters(const Canvas& stage) {
    if (stage.live && !passed && (rest += stage.ctx->dt) >= turnAfter - 1e-4f) rest = 0, front++;
    const float at = look.motion ? stage.Bounce(stage.Id("turn"), float(front), 80.6f, 15.53f) : float(front);
    const int middle = int(std::floor(at + .5f));
    {
        const Clip c(stage, {408, 8, 584, 684});
        for (const int side : {-2, 2, -1, 1, 0}) {
            const int i = middle + side;
            const float away = float(i) - at;
            if (std::abs(away) < 1.7f) Card(c, (i % gameCount + gameCount) % gameCount, std::abs(away) < 1e-3f ? 0 : away);
        }
        // a poster at the side is a way to it as well
        if (c.Click(c.Id("before"), {408, 130, 116, 420})) front--, rest = 0;
        if (c.Click(c.Id("after"), {876, 130, 116, 420})) front++, rest = 0;
    }
    Line(stage, 427.8f, 53.88f, "Игры в Fluensia", ink::t1, type::bold22);

    const Box next{832, 32, 28, 28};
    const float lit = stage.Go(stage.Id("next lit"), stage.Hot(next), {.153f, ease::cssOut});
    stage.Fill(next, mix(look.tone, Brighter(look.tone), lit), 8);
    Icon(stage, 846, 46.2f, lnc::arrowRight, look.ink, 15);
    if (stage.Click(stage.Id("next"), next)) front++, rest = 0;

    Pane(stage, {662, 606, 76, 20}, 10);
    float x = 670;
    for (int i = 0; i < gameCount; i++) {
        float away = std::fmod(std::abs(float(i) - at), float(gameCount));
        away = std::min(away, float(gameCount) - away);
        const float on = unit(1 - away), wide = 8 + 16 * on;
        stage.Fill({x, 614, wide, 4}, ink::w(lerp(.35f, .98f, on)), 2);
        if (stage.Click(stage.Id("mark", i), {x - 2, 606, wide + 4, 20})) {        // the shorter way round
            int step = ((i - front) % gameCount + gameCount) % gameCount;
            front += step > 2 ? step - gameCount : step, rest = 0;
        }
        x += wide + 4;
    }
}
} // namespace fluensia
