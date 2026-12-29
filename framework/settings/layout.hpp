#pragma once
#include "../headers/base.hpp"

// Measures of the menu window in units: one unit is one pixel when "Масштаб меню" stands at 100 %.
namespace fluensia::layout {
inline constexpr float menuW = 980, menuH = 640, menuRound = 20;
// sidebar
inline constexpr float sideW = 208, navX = 12, navW = 184, navH = 32, navRound = 8, navIcon = 31, navText = 49.7f;
inline constexpr float navY[]{128, 162, 196, 241, 275, 309, 343, 388, 433, 467, 501, 535}, navLine[]{218.5f, 365.5f, 410.5f};
inline constexpr float searchY = 84, searchH = 32;
inline constexpr rez::Box profile{12, 580, 184, 48};
// page
inline constexpr float titleX = 224, titleY = 29.7f, tabY = 70, tabH = 28, tabGap = 6.4f, tabPad = 12, tabLead = 6, clipTop = 60;
inline constexpr float firstCard = 85, firstTabbed = 125;
} // namespace fluensia::layout
