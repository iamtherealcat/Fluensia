#include "../headers/launcher.hpp"
#include "../headers/pane.hpp"

namespace fluensia {
namespace {
constexpr const char* titles[Launcher::pageCount]{"Игры", "Мастерская", "Обновления", "Аккаунт", "Настройки"};
const Shape* const outlines[]{&lnc::grid, &lnc::diamond, &lnc::document, &lnc::person, &lnc::gear};
const Shape* const filled[]{&lnc::gridFilled, &lnc::diamondFilled, &lnc::documentFilled, &lnc::personFilled, &lnc::gearFilled};
constexpr Box frame{0, 0, Launcher::width, Launcher::height}, content{64, 8, 928, 684};
constexpr float change = .458f, changeAfter = 1.5f / 60;       // sign-in to pages: the new view fades in over the blurred old one
constexpr Way leave{.18f, ease::cssOut}, rename{.32f, {.15f, 0, .2f, 1}};      // the old page goes and sinks; the title of the new one takes over
constexpr float sink = 6.5f;
constexpr Box rows{84, 150, 564, 441.4f};       // of the page Настройки: what scrolls there, and how far
constexpr float rowsEnd = 324;
} // namespace

bool Launcher::Start(Gpu& gpu, Context& ctx) {
    return LauncherShaders(gpu) && library.Start(gpu) && workshop.Start(gpu, ctx) && updates.Start(gpu, ctx) && account.Start(gpu, ctx) && settings.Start(gpu, ctx);
}
void Launcher::Open(Page to) {
    if (to == page) return;
    before = page, page = to, age = gone = 0;
}
void Launcher::Enter(bool pages) {
    if (inside == pages) return;
    inside = pages, since = 0, page = before = Games, age = gone = 9;
}
void Launcher::Go(const Destination& to) {
    switch (to.kind) {
    case Destination::Page: return Open(Page(to.index));
    case Destination::Game: return library.Choose(to.index), Open(Games);
    case Destination::Addition: workshop.Command({"workshop", "show", std::to_string(to.index)}); return Open(Workshop);
    case Destination::Setting: {
        const auto& row = settingRows[size_t(to.index)];
        const float way = row.scrolls ? std::clamp(row.box.Center().y - rows.Center().y, 0.f, rowsEnd) : 0;
        if (row.scrolls) settings.Command({"settings", "scroll", std::to_string(way)});
        found = row.box, found.y -= way, pointing = 0;
        return Open(Settings);
    }
    default: help.open = true;
    }
}
void Launcher::Back() { open = true, left = 0, library.Quit(); }
void Launcher::Command(const std::vector<std::string>& words) {
    if (words.empty() || workshop.Command(words) || updates.Command(words) || account.Command(words) || settings.Command(words) || words[0] != "launcher") return;
    const std::vector<std::string> rest(words.begin() + 1, words.end());
    if (rest.empty()) return;
    const int value = rest.size() > 1 ? std::atoi(rest[1].c_str()) : 0;
    if (rest[0] == "page") Enter(true), since = 9, page = before = Page(std::clamp(value, 0, pageCount - 1)), age = gone = 9;      // at once
    if (rest[0] == "help") help.open = value != 0;
    if (rest[0] == "search") quick.Open();
    door.Command(rest), library.Command(rest);
}

void Launcher::Place(const Canvas& stage) {
    const ImVec2 size{stage.ctx->size.x / stage.z, stage.ctx->size.y / stage.z};
    const float most = std::max(scale, std::min({(size.x - 60) / width, (size.y - 60) / height, 1.5f}));
    const float goal = wide ? most : scale, w = 2 * pi / .35f;
    if (!look.motion) stage.ctx->springs[stage.Id("launcher size")] = {goal, 0, goal};
    const float at = stage.Bounce(stage.Id("launcher size"), goal, w * w, 1.8f * w);
    if (at == goal) launcherScale = goal;       // the text is made anew for the size at which it stays
    const ImVec2 middle = moved ? window.Center() : ImVec2{size.x / 2, size.y / 2};
    window = {middle.x - width * at / 2, middle.y - height * at / 2, width * at, height * at};
    if (screen.x != size.x || screen.y != size.y || stage.ctx->active == 0) {       // some of its header stays within reach
        window.x = std::clamp(window.x, 160 - window.w, size.x - 160), window.y = std::clamp(window.y, 0.f, std::max(0.f, size.y - 90));
        screen = size;
    }
}
void Launcher::Draw(const Canvas& stage) {
    const float dt = stage.ctx->dt;
    if (!open) { left += dt; return; }
    Place(stage);
    const float at = window.w / width;
    const Canvas c = stage.At(window.x, window.y).Scaled(at).In("launcher").Moving(at != launcherScale);
    if (door.accepted) Enter(true), door.accepted = false;
    if (account.leave) account.leave = false, door.Reset(), Enter(false);
    if (settings.go >= 0) Open(Page(std::min(settings.go, pageCount - 1))), settings.go = -1;
    since += dt, age += dt, gone += dt;

    if (inside && !help.open && !account.Asking() && ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_K)) {
        if (quick.open) quick.open = false;
        else quick.Open();
    }
    if (quick.chosen) Go(*quick.chosen), quick.chosen = nullptr;
    const bool asked = help.open || quick.open || account.Asking();
    const float t = (since - changeAfter) / change, p = look.motion ? ease::inOut(t) : 1.f;
    if (p >= 1) View(c.Dead(asked), inside, age);
    else {
        door.plate = inside ? 0.f : 1.f;
        View(c.Dead(), !inside, 9);
        Haze(c, 1);
        door.plate = 1;
        c.Begin();
        View(c.Dead(p < .5f), inside, since - .078f);
        c.End({.box = frame, .radius = -28, .opacity = p});
    }
    if (inside) account.Dialog(c);
    quick.Draw(c);
    help.Draw(c);
    library.Progress(c);
    DrawToast(c, library.Busy() ? 106.f : 0.f);
    if (library.started) library.started = false, open = false, left = 0;

    // what is left of the header and the sidebar moves the window
    const ImGuiID drag = c.Id("move");
    const bool grip = c.Drag(drag, inside ? Box{0, 0, width, 72} : Box{0, 0, width, 100}) || (inside && c.Drag(drag, {0, 0, 64, height}));
    if (grip) {
        const ImVec2 to = c.Mouse();
        window.x += (to.x - c.ctx->grab.x) * at, window.y += (to.y - c.ctx->grab.y) * at, moved = true;
    }
}
void Launcher::View(const Canvas& c, bool pages, float seconds) {
    FramePane(c, frame, -28);
    if (!pages) {
        door.Draw(c);
        Header(c, false);
        return;
    }
    Sky(c, content, 20, 1.25f);
    Header(c, true);
    if (gone < leave.seconds && look.motion) {
        const float p = leave.curve(gone / leave.seconds), q = leave.curve((gone - .01f) / leave.seconds);
        c.Begin();
        Show(c.At(0, sink * p).Moving().Dead(), before, 9);
        c.End({.box = content, .opacity = 1 - q});
    }
    Show(c, page, look.motion ? seconds : 9);
    // the row that the search has found lights up for a moment
    if (pointing >= 0 && ((pointing += c.ctx->dt) > 1.7f || page != Settings || ImGui::GetIO().MouseWheel != 0)) pointing = -1;
    if (pointing >= 0) c.Fill(found, ink::w(.075f * ease::cssOut(unit((pointing - .25f) / .2f)) * (1 - ease::cssOut(unit((pointing - 1.2f) / .5f)))), 14);
    Sidebar(c);
}
void Launcher::Show(const Canvas& c, Page which, float seconds) {
    switch (which) {
    case Workshop: return workshop.Draw(c, seconds);
    case Updates: return updates.Draw(c, seconds);
    case Account: return account.Draw(c, seconds);
    case Settings: return settings.Draw(c, seconds);
    default: return library.Draw(c, seconds);
    }
}
void Launcher::Sidebar(const Canvas& stage) {
    const Canvas c = stage.In("sidebar");
    Icon(c, 31.92f, 31.94f, lnc::logoMark, ink::t1, 21.76f);
    for (int i = 0; i < pageCount; i++) {
        const Box b{12, 64 + 44 * float(i), 40, 40};
        const bool on = page == i;
        if (on) c.Fill(b, ink::w(.13f), 12);
        Icon(c, 32, b.y + 20, on ? *filled[i] : *outlines[i], on ? ink::t1 : ink::w(.72f), 20);
        if (c.Click(c.Id("page", i), b)) Open(Page(i));
    }
    Icon(c, 32, 623, lnc::chatQuestion, ink::w(.7f), 20);
    if (c.Click(c.Id("help"), {12, 603, 40, 40})) help.open = true;
    c.Disc(32, 668, 13, look.tone);
    Line(c, 32, 672.47f, "R", look.ink, type::bold12, .5f);
    if (c.Click(c.Id("person"), {17, 653, 30, 30})) Open(Account);
}
void Launcher::Header(const Canvas& stage, bool pages) {
    const Canvas c = stage.In("header");
    if (pages) {
        const auto title = [&](const Canvas& q, Page which) { Line(q, 84, 53.85f, titles[which], ink::t1, type::bold22); };
        const float p = look.motion ? rename.curve(age / rename.seconds) : 1.f;
        if (p < 1) title(c.Fade(1 - p), before);
        title(p < 1 ? c.Fade(p) : c, page);
        const Box search{754, 32, 106, 28};
        const float lit = c.Go(c.Id("search lit"), c.Hot(search), {.15f, ease::cssOut});
        Pane(c, search, 14);
        if (lit > 0) c.Fill(search, ink::w(.05f * lit), 14);
        if (c.Click(c.Id("search"), search)) quick.Open();
        Icon(c, 772.51f, 45.94f, lnc::search, ink::w(.93f), 14);
        Line(c, 787.47f, 50.85f, "Поиск", ink::t1, type::text13);
        Icon(c, 837.4f, 45.9f, lnc::command, ink::t2, 7.8f, 2);
        Line(c, 840.9f, 50.1f, "K", ink::t2, type::text11);
    }
    if (Round(c, c.Id("size"), 886, 46, 28, lnc::expand, 13)) wide = !wide;
    if (Round(c, c.Id("hide"), 922, 46, 28, lnc::minus, 13)) minimize = true;
    if (Round(c, c.Id("close"), 958, 46, 28, lnc::close, 13)) close = true;
}
} // namespace fluensia
