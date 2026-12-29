#include "../headers/faces.hpp"
#include "../data/ids.h"

namespace fluensia {
void MenuFonts(rez::FontSet& f) {
    constexpr float even = .62f;                // width of a digit where all have the same
    f.Add(fRow, FONT_600, 13, -.125f);
    f.Add(fNav, FONT_600, 13, -.13f);
    f.Add(fTitle, FONT_700, 20);
    f.Add(fBrand, FONT_700, 15, -.15f);
    f.Add(fValue, FONT_600, 12, 0, even);
    f.Add(fHint, FONT_600, 11.5f, -.115f);
    f.Add(fPop, FONT_600, 12, -.12f);
    f.Add(fMeter, FONT_600, 11.5f, -.33f, even);
    f.Add(fSign, FONT_700, 11.5f);
    f.Add(fGroup, FONT_600, 12);
    f.Add(fCrumb, FONT_600, 21);
    f.Add(fSmall, FONT_600, 11);
    f.Add(fKey, FONT_600, 10);
    f.Add(fButton, FONT_700, 13);
    f.Add(fPush, FONT_700, 14, -.135f);
    f.Add(fHead, FONT_700, 14);
    f.Add(fTiny, FONT_600, 9);
    f.Add(fMark, FONT_600, 11, 0, even);
}
} // namespace fluensia
