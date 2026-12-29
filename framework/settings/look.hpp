#pragma once
#include "../headers/base.hpp"

// How both windows look: what the user chooses on the settings pages, and the colours that follow from it at this moment.
namespace fluensia {
using namespace rez;

enum Theme { tDay, tSunset, tNight, tMono, themeCount };
inline constexpr const char* themeNames[themeCount]{"День", "Закат", "Ночь", "Моно"};
inline constexpr int accentCount = 6;
inline constexpr ImU32 accents[accentCount]{hex(0xEBEAEC), hex(0x669AFF), hex(0xA688FE), hex(0xFF82B5), hex(0xFF9C5B), hex(0xF3C84C)};      // white, blue, purple, pink, orange, yellow

// the colours of one sky
struct Palette {
    ImU32 sky[3]{};                                 // top, middle and bottom, also of the plain gradient outside of the window
    ImU32 glow = 0, light = 0, body = 0, shade = 0, deep = 0;       // steps of the clouds from the lit side to the dark one
    ImU32 thin = 0;                                 // streaks high up
};
extern const Palette palettes[themeCount];
Palette blend(const Palette& a, const Palette& b, float t);

struct Look {
    int theme = tDay;
    ImU32 accent = accents[5];              // to change it without a transition (colour picker) set `tone` as well
    bool solid = false;                     // panes without glass
    float clear = 55;                       // launcher: "Прозрачность", per cent
    int haze = 1;                           // launcher: "Размытие", 1 to 4
    int grain = 5;                          // launcher: "Размер пикселя", 4 to 10 of its points
    float dim = 10;                         // menu: "Затемнение", per cent
    int blur = 2;                           // menu: "Размытие", 1 to 4
    int pixel = 4;                          // menu: "Пиксель облаков"
    bool drift = true;                      // the clouds move
    bool motion = true;                     // animations of the interface
    bool black = false;                     // the menu hides the sky

    // what is seen now: it moves towards the choice
    Palette now = palettes[tDay];
    ImU32 around[3]{palettes[tDay].sky[0], palettes[tDay].sky[1], palettes[tDay].sky[2]};       // the plain gradient follows more slowly
    float firm = 0, firmSide = 0;           // 1: the cards and the sidebar are solid
    ImU32 tone = accents[5];                // the accent
    ImU32 ink = hex(0x18181B);              // text and icons on the accent
    ImU32 Lit() const { return mix(tone, white, .1f); }     // accent under the pointer

    void Step(float dt);                    // once per frame
    void Jump();                            // to the choice without a transition

private:
    struct Change { float age = 0; bool on = false; float Go(float dt, const Way& way, float wait = 0); };
    int lastTheme = tDay;
    ImU32 lastAccent = accents[5], fromTone = accents[5], fromAround[3]{};
    bool lastSolid = false;
    float fromFirm = 0, fromSide = 0;
    Palette from = palettes[tDay];
    Change picture, gradient, colour, cards, side;
};
inline Look look;

// text and lines on dark panes
inline constexpr ImU32 text1 = hex(0xFFFFFF, .98f), text2 = hex(0xFFFFFF, .55f), text3 = hex(0xFFFFFF, .35f);
inline constexpr ImU32 plateColour = hex(0x18181B);       // darker areas inside a pane: at .5 over the glass
} // namespace fluensia
