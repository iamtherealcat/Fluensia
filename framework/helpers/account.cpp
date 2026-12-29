#include "../headers/account.hpp"
#include "../settings/workshop_content.hpp"
#include "../headers/pane.hpp"
#include "../headers/workshop_parts.hpp"

namespace fluensia {
namespace {
constexpr Box subscription{84, 80, 632, 312}, offers{84, 408, 632, 264}, device{732, 80, 240, 592}, dialog{280, 147.6f, 440, 404.8f};
constexpr float pictureH = 124;                 // of the dialog
constexpr float daysLeft = 23, daysAll = 30;
constexpr const char *key = "FLU3–••••–••••–Q8LM", *hardware = "B4E9–••••–••••–27D1";

// the dots in the bar: less light in every channel, so they stay as colourful as the accent
ImU32 Deeper(ImU32 accent) {
    ImU32 out = accent & 0xff000000;
    for (int at = 0; at < 24; at += 8) out |= ImU32(std::max(0, int(accent >> at & 255) - 69)) << at;
    return out;
}
void Soon(const Canvas& c) { ShowToast(*c.ctx, "Оплата скоро появится", &lnc::card); }
} // namespace

bool AccountPage::Start(Gpu& gpu, Context&) { return WorkshopShaders(gpu); }
bool AccountPage::Command(const std::vector<std::string>& words) {
    if (words.empty() || words[0] != "account") return false;
    if (words.size() > 2 && words[1] == "ask") asking = std::atoi(words[2].c_str()) != 0;
    return true;
}
void AccountPage::Draw(const Canvas& at, float age) {
    const Canvas c = at.In("account");
    Rising(c, subscription, age, 0, glide::accountAfter[0], [&](const Canvas& q) { Subscription(q, age); });
    Rising(c, offers, age, 1, glide::accountAfter[1], [&](const Canvas& q) { Plans(q); });
    Rising(c, device, age, 2, glide::accountAfter[2], [&](const Canvas& q) { Device(q); });
}

// ---------------------------------------------------------------- the subscription
void AccountPage::Subscription(const Canvas& c, float age) {
    Pane(c, subscription, -20);
    Line(c, 104.03f, 117.81f, plans[ownPlan].name, ink::t1, type::bold17);
    Icon(c, 545.14f, 111.52f, lnc::sealCheck, ink::w(.55f), 16);
    Line(c, 560.9f, 116.3f, "Активна до 3 декабря", ink::t1, type::text13);
    Line(c, 103.99f, 252.84f, "Осталось", ink::t2, type::text12);
    Line(c, 104.08f, 316.65f, "23", ink::t1, type::text56);
    Line(c, 175.97f, 316.81f, "дня", ink::t2, type::text20);
    if (Capsule(c, c.Id("extend"), {596, 278, 100, 40}, "Продлить")) Soon(c);

    Plate(c, {88, 338, 624, 50}, -16);
    // the bar runs far beyond its value and comes back
    constexpr Box bar{104, 357, 494, 12};
    const float up = ease::cssOut(age / glide::barUp), back = glide::barTurn(unit((age - glide::barTurns) / glide::barBack));
    const float part = look.motion ? lerp(glide::barTop * up, daysLeft / daysAll, back) : daysLeft / daysAll;
    const Box filled{bar.x, bar.y, std::max(bar.h, bar.w * part), bar.h};
    c.Fill(bar, ink::w(.08f), bar.h / 2);
    c.Fill(filled, look.tone, bar.h / 2);
    Bubbles(c, c.Id("days"), filled, Deeper(look.tone), 39.8f);
    Line(c, 612.39f, 367.81f, "23 из 30 дней", ink::t2, type::text13);
}
void AccountPage::Plans(const Canvas& stage) {
    for (int i = 0; i < int(std::size(plans)); i++) {
        const Plan& p = plans[i];
        const Canvas c = stage.In(i).At(offers.x + 216 * float(i), offers.y);
        Pane(c, {0, 0, 200, offers.h}, -20);
        Plate(c, {8, 8, 184, 101}, -12);
        Line(c, 100, 39.8f, p.name, ink::t2, type::text15, .5f);
        const float price = c.Width(p.price, type::heavy26), left = 100 - (price + 4 + c.Width(p.term, type::text12)) / 2;
        Line(c, left, 85.4f, p.price, ink::t1, type::heavy26);
        Line(c, left + price + 4, 84.76f, p.term, ink::t2, type::text12);
        float y = 137.82f;
        for (const char* line : p.lines) Line(c, 100, y, line, ink::t1, type::text12, .5f), y += 29;
        const Box button{8, 216, 184, 40};
        if (i != ownPlan) {
            if (Capsule(c, c.Id("buy"), button, "Купить")) Soon(c);
        } else if (Capsule(c, c.Id("buy"), button, "Твой тариф", nullptr, Tone::Neutral)) ShowToast(*c.ctx, "Этот тариф уже активен", &lnc::sealCheck);
    }
}

// ---------------------------------------------------------------- key and device
void AccountPage::Device(const Canvas& c) {
    Pane(c, device, -20, .105f);
    Line(c, 748, 110.78f, "Ключ", ink::t1, type::semi14);
    Line(c, 748, 131.81f, "Никому его не показывай", ink::t2, type::text12);
    c.Fill({748, 148, 208, 40}, ink::w(.09f), -12);
    Masked(c, 759.9f, 172.7f, key, ink::t1, type::mono13);
    if (Round(c, c.Id("copy"), 936, 168, 32, lnc::copy, 16)) ImGui::SetClipboardText(key), ShowToast(*c.ctx, "Ключ скопирован", &lnc::copy);
    c.Fill({748, 223.5f, 208, 1}, ink::w(.06f));

    Line(c, 748, 276.3f, "Устройство", ink::t1, type::semi14);
    for (const float y : {296.5f, 346.5f}) c.Fill({748, y, 32, 32}, ink::w(.08f), -8);
    Icon(c, 764, 312.5f, lnc::monitor, ink::w(.52f), 16);
    Line(c, 791.93f, 305.34f, "Компьютер", ink::t2, type::text12);
    Line(c, 791.98f, 328.32f, "MacBook Air — Рабочий", ink::t1, type::text135);
    Icon(c, 763.88f, 362.38f, lnc::chip, ink::w(.56f), 16);
    Line(c, 791.93f, 357.32f, "HWID", ink::t2, type::text12);
    Masked(c, 792.04f, 377.3f, hardware, ink::t1, type::mono127);
    c.Fill({748, 416.5f, 208, 1}, ink::w(.06f));

    Line(c, 748, 468.83f, "Привязка", ink::t1, type::semi14);
    float y = 489.81f;
    for (const char* line : {"Ключ работает только на этом", "компьютере. Сбросить привязку", "можно раз в месяц."}) Line(c, 748, y, line, ink::t2, type::text12), y += 17;
    if (Capsule(c, c.Id("reset"), {748, 540, 208, 40}, "Сбросить привязку", nullptr, Tone::Neutral)) asking = true;

    const Box out{748, 616, 208, 40};
    const float lit = glide::Go(c, c.Id("out lit"), c.Hot(out), glide::hover);
    c.Fill(out, ink::w(lerp(.05f, .07f, lit)), -12);
    Icon(c, 768.91f, 636, lnc::signOut, ink::t1, 16);
    Line(c, 789.95f, 641.32f, "Выйти", ink::t1, type::text14);
    Line(c, 943.9f, 640.82f, userName, ink::t2, type::text13, 1);
    if (c.Click(c.Id("out"), out)) leave = true;
}

// ---------------------------------------------------------------- the question before the reset
void AccountPage::Dialog(const Canvas& stage) {
    const Canvas c = stage.In("reset dialog");
    const float behind = glide::Go(c, c.Id("behind"), asking, asking ? glide::dialogBlur : glide::dialogHide);
    const float seen = glide::Go(c, c.Id("seen"), asking, asking ? glide::dialogShow : glide::dialogHide);
    if (behind <= 0 && seen <= 0) return;
    Haze(c, behind);
    c.Fill({0, 0, 1000, 700}, ink::k(.12f * behind), -28);
    // it grows a little when it comes and shrinks when it goes
    const float size = lerp(asking ? .96f : .98f, 1, seen);
    const bool still = seen >= 1;
    const Canvas q = (still ? c : c.Moving()).Dead(!asking);
    if (!still) c.Begin();
    q.Shadow(dialog, 24, 29, ink::k(.41f), {0, 12.5f});
    q.Fill(dialog, hex(0x1e2020, .7f), -24);
    const Box picture{dialog.x, dialog.y, dialog.w, pictureH};
    {
        const Clip top(q, picture);             // only its upper corners are round
        StillSky(top, {picture.x, picture.y, picture.w, picture.h + 30}, -24, look.now, 3, {picture.w, picture.h});
    }
    Line(q, 303.82f, 305.39f, "Сбросить привязку?", ink::t1, type::bold17);
    Line(q, 303.85f, 332.37f, "Ключ отвяжется от этого компьютера, и ты сможешь войти с", ink::t2, type::text13);
    Line(q, 303.85f, 350.36f, "ним на другом.", ink::t2, type::text13);
    const struct { const Shape& icon; float light; const char *title, *about; float y; } points[]{
        {lnc::monitorFilled, .59f, "Привяжется заново", "К первому компьютеру, на котором введёшь ключ", 385.33f},
        {lnc::stopwatch, .51f, "Только раз в месяц", "Следующий сброс откроется через месяц", 436.33f},
    };
    for (const auto& p : points) {
        Icon(q, 313.03f, p.y - 5.79f, p.icon, ink::w(p.light), 18);
        Line(q, 333.86f, p.y, p.title, ink::t1, type::text14);
        Line(q, 333.86f, p.y + 20, p.about, ink::t2, type::text12);
    }
    const Box no{304, 492.5f, 194, 40}, yes{502, 492.5f, 194, 40};
    q.Fill(no, ink::w(.016f), 20);
    if (Capsule(q, c.Id("no"), no, "Отмена", nullptr, Tone::Neutral)) asking = false;
    if (Capsule(q, c.Id("yes"), yes, "Сбросить")) asking = false, ShowToast(*c.ctx, "Привязка сброшена", &lnc::sealCheck);
    // a click beside it closes it as well
    if (q.Press({0, 0, 1000, 700}) && !dialog.Has(q.Mouse())) asking = false;
    if (q.live && ImGui::IsKeyPressed(ImGuiKey_Escape, false)) asking = false, c.ctx->taken = true;
    if (!still) c.End({.box = {0, 0, 1000, 700}, .opacity = seen, .scale = size, .pivot = dialog.Center()});
}
} // namespace fluensia
