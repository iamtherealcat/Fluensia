#include "../headers/menu.hpp"
#include "../settings/layout.hpp"
#include "../settings/motion.hpp"
#include "../settings/options.hpp"
#include "../settings/words.hpp"
#include "../settings/workshop_content.hpp"
#include "../headers/pane.hpp"
#include "../headers/pictures.hpp"
#include "../headers/rows.hpp"
#include "../headers/icons.hpp"

// The page Меню of the window: what is changed there is seen at once.
namespace fluensia {
namespace {
enum { gCommon, gLook, gSky, gService };
enum { cLanguage, cMenu, cEsp, cWindows, cUnits };
enum { lStyle, lMaterial, lDim, lBlur, lSwitches, lReset };
enum { sPixel, sDrift };
enum { vSafe, vSync, vOver, vAbout, vChat };
constexpr float tileW = 75, tileH = 54, tilePitch = 87, tileTop = 14, tileLabel = 81.8f;
// the four skies out of focus, behind the small window of a tile: its upper and its lower end
constexpr ImU32 hazeTop[]{hex(0x788A91), hex(0x604668), hex(0x151630), hex(0x2A2A2B)}, hazeLow[]{hex(0xA5A5A0), hex(0x96695A), hex(0x2D2A5A), hex(0x6B6B6B)};

// The accent of a colour: one that is too dark to be seen on the panels becomes white
ImU32 Bright(ImU32 c) {
    const float light = .299f * float(c & 255) + .587f * float(c >> 8 & 255) + .114f * float(c >> 16 & 255);
    return light < 32 ? 0xffffffff : c | 0xff000000;
}
bool Light(int theme) { return theme == tDay || theme == tSunset; }
float Percent(const Row& r) { return float(std::atof(r.options[size_t(r.choice)].c_str())) / 100; }
void Take(Row& r, float part) {
    for (int i = 0; i < int(r.options.size()); i++) if (std::abs(float(std::atof(r.options[size_t(i)].c_str())) / 100 - part) < .005f) r.choice = i;
}
} // namespace

std::array<double, 14> Menu::States() const {
    return {double(language), double(units), scale, espScale, windowScale, double(look.theme), double(look.accent), double(look.solid), look.dim, double(look.blur), double(design), double(look.pixel), double(look.drift), double(look.black)};
}
void Menu::Follow() {
    auto& g = pages[pMenu].tabs[0].groups;
    auto &common = g[gCommon].rows, &view = g[gLook].rows, &sky = g[gSky].rows;
    common[cLanguage].choice = language, common[cUnits].choice = units;
    Take(common[cMenu], scale), Take(common[cEsp], espScale), Take(common[cWindows], windowScale);
    view[lStyle].choice = Light(look.theme);
    if (((Bright(view[lStyle].paint.First()) ^ look.accent) & 0xffffff) != 0) view[lStyle].paint = Paint::Of(look.accent);
    view[lMaterial].choice = look.solid, view[lDim].value = look.dim, view[lBlur].value = float(look.blur);
    view[lDim].dead = view[lBlur].dead = look.solid;
    view[lSwitches].choice = int(design);
    sky[sPixel].value = float(look.pixel), sky[sDrift].on = look.drift;
    g[gService].rows[vOver].on = building >= 0 ? wantBlack : look.black;
}
void Menu::Apply() {
    auto& g = pages[pMenu].tabs[0].groups;
    auto &common = g[gCommon].rows, &view = g[gLook].rows, &sky = g[gSky].rows;
    language = common[cLanguage].choice, units = common[cUnits].choice;
    scale = Percent(common[cMenu]), espScale = Percent(common[cEsp]), windowScale = Percent(common[cWindows]);
    if ((view[lStyle].choice == 1) != Light(look.theme)) look.theme = view[lStyle].choice ? tDay : tNight;
    if (const ImU32 accent = Bright(view[lStyle].paint.First()); accent != look.accent) look.accent = look.tone = accent;     // follows the hand without a transition
    look.solid = view[lMaterial].choice == 1, look.dim = view[lDim].value, look.blur = int(view[lBlur].value + .5f);
    design = Design(view[lSwitches].choice);
    look.pixel = int(sky[sPixel].value + .5f), look.drift = sky[sDrift].on;
    if (view[lReset].pressed) {
        look.theme = first.theme, look.accent = first.accent, look.solid = first.solid, look.dim = first.dim, look.blur = first.blur;
        design = Design::Checkbox, view[lStyle].paint = Paint::Of(look.accent);
    }
    if (building < 0 && g[gService].rows[vOver].on != look.black) building = 0, wantBlack = !look.black;
}

// the four skies, each with a small window on it
void Menu::Tiles(const Canvas& c, float x, float y) {
    for (int i = 0; i < themeCount; i++) {
        const Box b{x + 14 + tilePitch * float(i), y + tileTop, tileW, tileH};
        const float on = c.Go(c.Id("tile", i), look.theme == i ? 1.f : 0.f, motion::tab), over = c.Go(c.Id("tile over", i), c.Hot(b) && !Held(c, c.Id("take", i)) ? 1.f : 0.f, motion::hover);
        if (c.Click(c.Id("take", i), b.Grow(4, 10))) {
            look.theme = i;
            pages[pMenu].tabs[0].groups[gLook].rows[lStyle].choice = Light(i);      // or Apply() takes the style of before for the wish
        }
        // the picture and the small window fade one by one, so the clouds shimmer through the window; under the pointer the tile is one picture
        const float light = lerp(.55f, 1, on), size = lerp(1, .985f, c.Go(c.Id("held", i), Held(c, c.Id("take", i)) ? 1.f : 0.f, motion::press));
        const bool one = over > 0 || size < 1;
        {
            const Arrival tile(c, b, {one ? light : 1, 0, size, {}});
            const Canvas back = tile.Fade(one ? 1 : light);
            if (const auto picture = Picture(Art::Theme, i)) back.Picture(picture, b, -8);
            else SmallSky(back, b, -8, i);
            {
                const Box mini{b.x + 15, b.y + 11, 45, 32};
                const Arrival k(tile, mini, {one ? 1 : light, 0, 1, {}});
                const auto glass = [&](ImU32 color, float at) { return mix(color, mix(hazeTop[i], hazeLow[i], at), .05f); };
                k.Fill(mini, hex(0x111415, .94f), -3);
                k.Gradient({mini.x + 3, mini.y + 3, 9, 26}, glass(hex(0x242528), 0), glass(hex(0x242528), 1), 1, 0, 1);
                for (int n = 0; n < 3; n++) k.Fill({mini.x + 14, mini.y + 3 + 9.35f * float(n), 28, 7.3f}, glass(hex(0x2D2E30), .5f * float(n)), 1);
            }
            tile.Fill(b, Ink(lerp(.047f, .067f, on) * over), -8);
        }
        c.Text(b.Center().x, y + tileLabel, Word(themeNames[i]), Ink(light), fHint, .5f);
    }
}

void Menu::OpenChat(const Canvas& c, ImGuiID id, Box b) {
    constexpr float w = 288, h = 253.3f, pad = 10.4f, head = 42.2f, pitch = 45.9f;
    OpenUnder(c, id, b, w, h, [this](Canvas& p, Popup&) {
        p.Text(pad, 24.3f, Word("Чат"), Ink(1), fHead);
        p.Text(w - pad, 24.1f, Word("3 в сети"), Ink(.36f), fSmall, 1);
        p.Fill({pad, head, w - 2 * pad, .8f}, Ink(.06f));
        const Box view{0, head + 1, w, 168}, line{pad, 215.1f, w - 2 * pad, 28};
        const float all = 15 + pitch * float(chat.size());
        {
            const Clip in(p, view);
            const ImGuiID roll = in.Id("roll");
            if (in.Get(sub(roll, 5)) != float(chat.size())) in.Set(sub(roll, 5), float(chat.size())), in.ScrollTo(roll, std::max(0.f, all - view.h));
            const float at = in.Scroll(roll, view, all);
            for (int i = 0; i < int(chat.size()); i++) {
                const Line& l = chat[size_t(i)];
                const float y = 61.7f + pitch * float(i) - at, name = in.Text(pad, y, l.who, Ink(.6f), fValue);
                in.Text(pad + name + 7, y, l.when, Ink(.36f), fMark);
                in.Text(pad, y + 18.9f, in.Fit(l.text, w - 2 * pad, fPop), Ink(1), fPop);
            }
        }
        p.Fill(line, Ink(.08f), -8);
        const bool enter = ImGui::IsKeyPressed(ImGuiKey_Enter, false) && ImGui::GetFocusID() != 0;
        p.Field(p.Id("message"), {line.x + 10, line.y, line.w - 44, line.h}, message, Word("Сообщение"), Ink(1), Ink(.6f), fPop, 0, 60);
        if ((IconButton(p, p.Id("send"), line.Right() - 14, line.Center().y, icon::send, message.empty() ? .6f : 1) || enter) && !message.empty())
            chat.push_back({userName, Format("21:%02d", 5 + int(chat.size())), std::exchange(message, {})});
    }, motion::rise);
}
void Menu::OpenAbout(const Canvas& c, ImGuiID id, Box b) {
    constexpr float w = 232, pad = 10.8f;
    OpenUnder(c, id, b, w, 172, [](Canvas& p, Popup&) {
        p.Symbol(24, 30, icon::logo, look.tone, icon::logo.w * .28f);
        p.Text(42, 23, "Fluensia", Ink(1), fHead);
        p.Text(42, 39.5f, "v 0.7.3", Ink(.35f), fMark);
        p.Fill({pad, 58, w - 2 * pad, .8f}, Ink(.06f));
        static constexpr const char* lines[][2]{{"Сборка", "2026.12"}, {"Поддержка", "support@example.com"}};
        for (int i = 0; i < 2; i++) {
            const float y = 76 + 26 * float(i);
            p.Text(pad, y, Word(lines[i][0]), Ink(.6f), fValue);
            p.Text(w - pad, y, lines[i][1], Ink(1), fValue, 1);
        }
        // the search for a new version ends with the answer that this one is the newest
        const ImGuiID asked = p.Id("asked");
        const float since = p.Get(asked);
        if (since > 0) p.Set(asked, since + p.ctx->dt);
        const Box button{pad, 124, w - 2 * pad, 32};
        const bool busy = since > 0 && since < 1.1f, done = since >= 1.1f;
        if (PushButton(p.Dead(busy), p.Id("ask"), button, busy ? "Проверяю..." : done ? "Последняя версия" : "Проверить обновления", Tint::Plate, done ? &icon::check : nullptr)) p.Set(asked, .001f);
    });
}
void Menu::OpenProfile(const Canvas& c, ImGuiID id, Box b) {
    constexpr float line = 30, pad = 5.2f;
    OpenUnder(c, id, b, b.w, 2 * line + 2 * pad, [this, w = b.w](Canvas& p, Popup&) {
        const Box own{optionPad, pad, w - 2 * optionPad, line}, leave{optionPad, pad + line, w - 2 * optionPad, line};
        const auto entry = [&](const char* key, const Box& l, const Shape& shape, const char* text) {
            const float over = p.Go(p.Id(key), p.Hot(l) ? 1.f : 0.f, motion::hover);
            p.Fill(l, Ink(.05f * over), -8);
            p.Symbol(17, l.Center().y, shape, Ink(lerp(.6f, 1, over)), 20);
            p.Text(33, l.Center().y, Word(text), Ink(lerp(.6f, 1, over)), fRow);
            if (!p.Click(p.Id(key, 1), l)) return false;
            p.ctx->Close(p.seed);
            return true;
        };
        if (entry("own", own, icon::gear, "Настройки меню")) Open(pMenu);
        if (entry("leave", leave, icon::logout, "Закрыть меню")) close = true;
    });
}
} // namespace fluensia
