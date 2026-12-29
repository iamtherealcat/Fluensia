#pragma once
#include "host.hpp"

// Text roles of the menu window by weight and size in units; the numbers 0 to 39 belong to it. All are Manrope and made for the
// scale of the menu.
namespace fluensia {
enum MenuFace {
    fRow,           // 13 semibold: labels, values, pills, buttons
    fValue,         // 12 semibold, digits of one width: numbers beside a slider
    fHint,          // 11.5 semibold: tooltips
    fGroup,         // 12 semibold: titles above the cards, badges
    fTitle,         // 20 bold: title of the page
    fCrumb,         // 21 semibold: the way to a sub page
    fNav,           // 13 semibold: entries of the sidebar
    fBrand,         // 15 bold: name of the program
    fSmall,         // 11 semibold: remarks
    fKey,           // 10 semibold: names of keys
    fButton,        // 13 bold: buttons that stand alone
    fHead,          // 14 bold: titles inside of cards and popups
    fTiny,          // 9 semibold
    fPush,          // 14 bold: PushButton
    fMeter,         // 11.5 semibold, digits of one width: numbers in the windows over the game
    fSign,          // 11.5 bold: name of the program there
    fMark,          // 11 semibold, digits of one width
    fPop,           // 12 semibold, a little tighter: rows and messages of small windows
    menuFaces
};
void MenuFonts(rez::FontSet& f);        // called in App::Fonts
} // namespace fluensia
