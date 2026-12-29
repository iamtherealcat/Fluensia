#include "../headers/settings.hpp"
#include "../headers/pane.hpp"
#include "../headers/workshop_parts.hpp"

namespace fluensia {
namespace {
constexpr Box appearance{84, 80, 564, 592}, launching{664, 80, 308, 424}, about{664, 520, 308, 152};
constexpr Box rows{84, 150, 564, 441.4f};       // they scroll below the heading
constexpr float content = 765.45f;              // height of all rows
constexpr float tileX = 108, tileY = 206, tilePitch = 132, tileW = 120, tileH = 83.3f;
constexpr float idle = .55f;                    // opacity of a theme that is not chosen
constexpr float light = 14 / 255.f;             // what lies under the pointer gets so much brighter

struct { bool shown = false; } sandbox;
void Sandbox(bool on) { sandbox.shown = on, SkyCommand({"sky", "outside", on ? "1" : "0"}); }
// The menu has the same three sliders: what is moved here counts for it as well
void Share() { look.dim = look.clear, look.blur = look.haze, look.pixel = look.grain; }

// The launcher itself, very small: frame with the sidebar, sky, panes, a card with a button
void Miniature(const Canvas& c, const Palette& colors) {
    constexpr ImU32 bright = ink::w(.98f), quiet = ink::w(.335f), line = ink::w(.55f), pane = hex(0x8e8e93, .275f);
    c.Fill({0, 0, tileW, tileH}, black, -12);
    constexpr float k = 4;                      // the clouds are made for a larger picture: finer than the smallest cells
    StillSky(c.Scaled(1 / k), {18.1f * k, 2.9f * k, 99 * k, 78.2f * k}, -8 * k, colors, 1.2f * k);
    Icon(c, 9.1f, 9.3f, lnc::logoMark, bright, 7);
    c.Fill({3.8f, 15.2f, 10.6f, 10.6f}, ink::w(.13f), -3);
    for (const float y : {20.5f, 29.7f, 38.5f, 47.4f, 65.3f}) c.Fill(Box::Around({9.05f, y}, 5.1f, 5.1f), y < 21 ? bright : ink::w(.58f), 1.5f);
    c.Disc(8.95f, 74.95f, 3, look.tone);
    c.Fill({23.8f, 9.9f, 22.2f, 4}, bright, 2);
    c.Fill({78.7f, 8.85f, 16.4f, 6.1f}, ink::w(.23f), 3.05f), c.Disc(99.95f, 11.9f, 3.05f, ink::w(.23f)), c.Disc(108.05f, 11.9f, 3.05f, ink::w(.23f));
    c.Fill({24.2f, 19.6f, 52.6f, 54.2f}, pane, -5);
    c.Fill({28.3f, 22.9f, 16.4f, 3.1f}, bright, 1.55f);
    c.Fill({25.6f, 29.1f, 49.8f, 44.1f}, ink::solid, -5);
    c.Fill({29.9f, 33.3f, 20.2f, 3.3f}, bright, 1.65f), c.Fill({30, 39.5f, 32, 2.1f}, quiet, 1), c.Fill({30, 44.5f, 24, 2.1f}, quiet, 1);
    c.Fill({29.9f, 62, 22, 7.1f}, look.tone, 3.55f), c.Fill({53.7f, 62, 14.8f, 7.1f}, ink::w(.095f), 3.55f);
    for (const float y : {19.7f, 48.7f}) {
        c.Fill({79.5f, y, 31.5f, 26.9f}, pane, -5);
        c.Fill({84.4f, y + 4.7f, 12.1f, 3}, bright, 1.5f), c.Fill({84.4f, y + 10.8f, 19.3f, 1.9f}, line, .95f), c.Fill({84.4f, y + 15.8f, 13.9f, 1.9f}, line, .95f);
    }
}
} // namespace

bool OutsideShown() { return sandbox.shown; }
bool SettingsPage::Start(Gpu& gpu, Context&) { return WorkshopShaders(gpu); }
bool SettingsPage::Command(const std::vector<std::string>& words) {
    if (words.empty() || words[0] != "settings") return false;
    if (words.size() > 2 && words[1] == "scroll") jump = float(std::atof(words[2].c_str()));
    if (words.size() > 2 && words[1] == "sandbox") Sandbox(std::atoi(words[2].c_str()) != 0);
    return true;
}
void SettingsPage::Draw(const Canvas& at, float age) {
    const Canvas c = at.In("settings");
    Rising(c, appearance, age, 0, glide::settingsAfter[0], [&](const Canvas& q) { Appearance(q); });
    Rising(c, launching, age, 1, glide::settingsAfter[1], [&](const Canvas& q) { Launching(q); });
    Rising(c, about, age, 2, glide::settingsAfter[2], [&](const Canvas& q) { About(q); });
}

// ---------------------------------------------------------------- how both windows look
void SettingsPage::Appearance(const Canvas& c) {
    Pane(c, appearance, -20, .105f);
    Line(c, 107.97f, 121.85f, "Оформление", ink::t1, type::bold17);
    const ImGuiID list = c.Id("rows");
    float offset = c.Scroll(list, rows, content);
    if (jump >= 0) c.ScrollTo(list, offset = jump), jump = -1;
    {
        const Clip view(c, rows);
        const Canvas q = view.At(0, -offset).Moving(c.Scrolling(list));
        Label(q, 108, 165.85f, "Тема", "Цвет неба за интерфейсом");
        Themes(q);
        Label(q, 108, 353.84f, "Песочница", "Окно с небом; на весь экран — без меню и Dock");
        const Box fold{526, 342.5f, 98, 32};
        q.Fill(fold, ink::w(.016f), 16);
        if (Capsule(q, q.Id("fold"), fold, sandbox.shown ? "Свернуть" : "Развернуть", nullptr, Tone::Neutral)) Sandbox(!sandbox.shown);
        Label(q, 108, 412.84f, "Акцент", "Цвет кнопок и выбранного");
        Accents(q);
        Label(q, 108, 471.86f, "Панели", "Стекло с размытием или плотный цвет");
        static constexpr std::string_view panes[]{"Стекло", "Плотные"};
        int chosen = look.solid;
        if (Segments(q, q.Id("panes"), {466.4f, 460.5f, 157.6f, 32}, panes, chosen)) look.solid = chosen == 1;
        Sliders(q);
        Label(q, 108, 815.86f, "Движение облаков", "Облака медленно плывут по небу");
        Toggle(q, q.Id("drift"), 584, 808.5f, look.drift);
        Label(q, 108, 874.86f, "Анимации интерфейса", "Плавные переходы между вкладками и блоками");
        Toggle(q, q.Id("motion"), 584, 867.5f, look.motion);
    }
    c.Fill({84, 591.4f, 564, 1}, ink::w(.05f));
    if (Capsule(c, c.Id("reset"), {108, 608, 516, 40}, "Сбросить оформление", nullptr, Tone::Neutral)) {
        const Look fresh;
        look.theme = fresh.theme, look.accent = fresh.accent, look.solid = fresh.solid, look.drift = fresh.drift, look.motion = fresh.motion;
        look.clear = fresh.clear, look.haze = fresh.haze, look.grain = fresh.grain;
        Share(), ShowToast(*c.ctx, "Оформление сброшено", &lnc::swatches);
    }
}
void SettingsPage::Themes(const Canvas& c) {
    // first the click, so that the old and the new one begin to change in the same frame
    for (int i = 0; i < themeCount; i++) if (c.Click(c.Id("theme", i), {tileX + tilePitch * float(i), tileY, tileW, tileH})) look.theme = i;
    for (int i = 0; i < themeCount; i++) Theme(c.In(i).At(tileX + tilePitch * float(i), tileY), c.Id("theme", i), i);
}
void SettingsPage::Theme(const Canvas& c, ImGuiID id, int i) {
    const Box tile{0, 0, tileW, tileH};
    const bool on = look.theme == i, over = c.Hot(tile), down = over && c.ctx->pressed == id && ImGui::IsMouseDown(0);
    const float p = unit(glide::fade.To(c, c.Id("on"), on)), seen = lerp(idle, 1, p);
    const float lit = glide::Go(c, c.Id("lit"), over && !down, glide::hover);
    const Canvas q = Held(c, id, tile);
    // Like in the original a tile at rest lets its parts shine through each other; under the pointer it is one picture
    if (lit > 0 || q.moving) {
        q.Begin();
        Canvas whole = q;
        whole.opacity = 1;
        Miniature(whole, palettes[i]);
        whole.Mix(Blend::Add), whole.Fill(tile, ink::w(light * lit), -12), whole.Mix(Blend::Over);
        q.End({.box = tile.Grow(2), .opacity = seen});
    } else Miniature(q.Fade(seen), palettes[i]);
    Line(c.Fade(1 - p), tileW / 2, 108.83f, themeNames[i], ink::t2, type::text12, .5f);
    Line(c.Fade(p), tileW / 2, 108.83f, themeNames[i], ink::t1, type::semi12, .5f);
}
void SettingsPage::Accents(const Canvas& stage) {
    const Canvas c = stage.In("accent");
    for (int i = 0; i < accentCount; i++) {
        const float x = 441 + 34 * float(i), y = 417.5f;
        const Box spot = Box::Around({x, y}, 34, 34);
        if (c.Click(c.Id("dot", i), spot)) look.accent = accents[i];
        const float p = glide::fade.To(c, c.Id("on", i), look.accent == accents[i]), lit = glide::Go(c, c.Id("lit", i), c.Hot(Box::Around({x, y}, 22, 22)), glide::hover);
        c.Disc(x, y, 8 + 3 * p, alpha(mix(accents[i], Brighter(accents[i]), lit), lerp(.6f, 1, unit(p))));
    }
}
void SettingsPage::Sliders(const Canvas& stage) {
    const Canvas c = stage.In("sliders");
    // one row: its place, what it is, the value as it is shown and as a part of the way; true while it is dragged
    const auto row = [&](const Canvas& q, const char* name, float y, const char* title, const char* text, std::string value, float part, float& at) {
        Label(q, 108, y, title, text);
        const bool share = value.back() == '%';  // the sign of the font would run together at this size
        Line(q, share ? 623.8f - q.Width("0", type::mono13) : 623.8f, y + 9.44f, share ? value.substr(0, value.size() - 1) : value, ink::t1, type::mono13, 1);
        if (share) Icon(q, 619.7f, y + 4.8f, lnc::percent, ink::t1, 11.9f);
        return Track(q, q.Id(name), {108, y + 42.14f, 516, 12}, part, at);
    };
    // solid panes have no glass to change
    const Canvas q = c.Fade(lerp(1, glide::dead, glide::Go(c, c.Id("solid"), look.solid, glide::deaden))).Dead(look.solid);
    float at = 0;
    if (row(q, "clear", 530.86f, "Прозрачность", "Насколько тёмное стекло", Format("%d%%", int(look.clear)), look.clear / 100, at)) look.clear = std::round(at * 20) * 5, Share();
    if (row(q, "haze", 625.86f, "Размытие", "Сила размытия под стеклом", Format("%d", look.haze), float(look.haze - 1) / 3, at)) look.haze = 1 + int(at * 3 + .5f), Share();
    if (row(c, "grain", 720.86f, "Размер пикселя", "Мельче — облака плавнее, крупнее — грубее", Format("%d pt", look.grain), float(look.grain - 4) / 6, at)) look.grain = 4 + int(at * 6 + .5f), Share();
}

// ---------------------------------------------------------------- start and updates of the program
void SettingsPage::Launching(const Canvas& c) {
    Pane(c, launching, -20, .105f);
    Line(c, 687.93f, 121.85f, "Запуск", ink::t1, type::bold17);
    Label(c, 688, 165.85f, "Режим по умолчанию", "Как Fluensia подключается к игре");
    Segments(c, c.Id("mode"), {688, 202, 260, 32}, startModes, preferences.mode);
    Label(c, 688, 271.35f, "Закрывать после запуска", "Fluensia закроется сама");
    Toggle(c, c.Id("closes"), 908, 264, preferences.closes);
    Label(c, 688, 333.35f, "Канал обновлений", "Stable надёжнее, в Beta новое раньше");
    Segments(c, c.Id("channel"), {688, 369.35f, 260, 32}, channels, preferences.channel);
    Label(c, 688, 438.88f, "Сообщать об обновлениях", "Покажем, когда выйдет");
    Line(c, 688, 475.86f, "новая версия", ink::t2, type::text12);
    Toggle(c, c.Id("tells"), 908, 440, preferences.tells);
}
void SettingsPage::About(const Canvas& c) {
    Pane(c, about, -20);
    c.Fill({688, 544, 40, 40}, black, -12);
    Icon(c, 707.87f, 563.96f, lnc::logoMark, ink::t1, 18);
    Icon(c, 780.44f, 553.16f, lnc::logoWord, ink::t1, 79.33f);
    Line(c, 739.98f, 579.33f, "Версия 1.0.0", ink::t2, type::text12);
    const std::string_view channel = channels[size_t(preferences.channel)];
    Swap(c, c.Id("chip"), channel, glide::tint, [&](const Canvas& q, std::string_view name) { Chip(q, 947.6f - q.Width(name, type::semi11) - 16, 554, name); });
    if (Capsule(c, c.Id("news"), {688, 608, 212, 40}, "Что нового", nullptr, Tone::Neutral)) go = 2;
    if (Round(c, c.Id("copy"), 928, 628, 40, lnc::copy, 20)) {
        ImGui::SetClipboardText(("Fluensia 1.0.0 " + std::string(channel)).c_str());
        ShowToast(*c.ctx, "Версия скопирована", &lnc::copy);
    }
}
} // namespace fluensia
