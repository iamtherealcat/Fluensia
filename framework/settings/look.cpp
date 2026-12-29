#include "look.hpp"

namespace fluensia {
namespace {
constexpr Way pictureWay{.23f, {.25f, .1f, .25f, 1}}, gradientWay{.4f, {.42f, 0, .58f, 1}}, colourWay{.3f, {.42f, 0, .58f, 1}};
// the panes of the menu become solid: the sidebar later than the cards; back to glass it is the quicker one
constexpr Way cardWay{.3f, {.165f, .84f, .44f, 1}}, sideWay{.18f, ease::cssOut}, sideBack{.06f, ease::cssOut};
constexpr float sideWait = .053f, backWait = .042f;
} // namespace

const Palette palettes[themeCount]{
    {{hex(0x6E858C), hex(0x879D9F), hex(0xA2B7B3)}, hex(0xFFF6D6), hex(0xEFE0B4), hex(0xD2C294), hex(0x8B998F), hex(0x566661), hex(0xBFCFCB)},
    {{hex(0x4B3E6C), hex(0x926672), hex(0xE08D6F)}, hex(0xFFE9C4), hex(0xFDD9A9), hex(0xEBAA87), hex(0x8B5B7B), hex(0x694848), hex(0xF0B08C)},
    {{hex(0x0B1230), hex(0x1B2549), hex(0x2A3865)}, hex(0xDBE5FF), hex(0xCBD3F3), hex(0x909AC9), hex(0x46517F), hex(0x1A2446), hex(0x66729E)},
    {{hex(0x28272A), hex(0x414043), hex(0x59585D)}, hex(0xF4F3F5), hex(0xE6E5E7), hex(0xAFAEB1), hex(0x6D6C70), hex(0x3B3A3D), hex(0x8A898E)},
};
Palette blend(const Palette& a, const Palette& b, float t) {
    Palette p;
    for (int i = 0; i < 3; i++) p.sky[i] = mix(a.sky[i], b.sky[i], t);
    for (auto v : {&Palette::glow, &Palette::light, &Palette::body, &Palette::shade, &Palette::deep, &Palette::thin}) p.*v = mix(a.*v, b.*v, t);
    return p;
}
float Look::Change::Go(float dt, const Way& way, float wait) {
    if (!on) return 1;
    age += dt;
    on = age < wait + way.seconds;
    return way.curve(unit((age - wait) / way.seconds));
}
void Look::Step(float dt) {
    if (theme != lastTheme) {
        lastTheme = theme, from = now;
        std::copy(around, around + 3, fromAround);
        picture = gradient = {0, true};
    }
    if (accent != lastAccent) {
        lastAccent = accent, fromTone = tone;
        colour = {0, tone != accent};
    }
    if (solid != lastSolid) lastSolid = solid, fromFirm = firm, fromSide = firmSide, cards = side = {0, true};
    if (picture.on) now = blend(from, palettes[theme], picture.Go(dt, pictureWay));
    if (gradient.on) {
        const float k = gradient.Go(dt, gradientWay);
        for (int i = 0; i < 3; i++) around[i] = mix(fromAround[i], palettes[theme].sky[i], k);
    }
    if (colour.on) tone = mix(fromTone, accent, colour.Go(dt, colourWay));
    if (cards.on) firm = lerp(fromFirm, float(solid), cards.Go(dt, cardWay, solid ? 0 : backWait));
    if (side.on) firmSide = lerp(fromSide, float(solid), side.Go(dt, solid ? sideWay : sideBack, solid ? sideWait : backWait));
}
void Look::Jump() {
    lastTheme = theme, lastAccent = accent, lastSolid = solid;
    now = palettes[theme], tone = accent, firm = firmSide = float(solid);
    std::copy(now.sky, now.sky + 3, around);
    picture = gradient = colour = cards = side = {};
}
} // namespace fluensia
