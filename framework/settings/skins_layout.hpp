#pragma once
#include "../headers/base.hpp"

// Measures of the page Скины in units of the menu window, and how its parts move.
namespace fluensia::skins {
using namespace rez;
// cards
inline constexpr float cardW = 113.33f, cardH = 126.4f, cardStepX = 125.33f, cardStepY = 138.46f, cardRound = 11;
inline constexpr float gridX = 224, gridW = 364;
inline constexpr float groupStep = 54.9f;               // from the last row to the first one of the next group, on top of the rows
inline constexpr float titleGap = 27;                    // the title of a group stands so far above its cards
// pages with cards: title, filter card, title, search field, cards
inline constexpr float viewTop = 60, viewBottom = 640, firstRow = 95.5f, filterY = 85, searchY = 258, searchH = 32, skinRow = 312.5f;
// head line
inline constexpr float headY = 30.2f, headTop = 16, headH = 28;
// right column
inline constexpr float rightX = 600, rightW = 364;
inline constexpr Box preview{600, 85, 364, 251.7f}, details{600, 348, 364, 252}, button{600, 592, 364, 32};
inline constexpr float detailsEnd = 580;                // the rows are cut here
inline constexpr float rowY[]{372, 412, 452, 492, 564}, rowLine[]{392, 432, 472, 543.8f};
inline constexpr Box wearBar{614, 508, 336, 8};
inline constexpr Box large{224, 60, 740, 564.6f};        // the preview over the whole page
inline constexpr Box tall{600, 85, 364, 495};           // the preview of an agent, and of a weapon without the rows
} // namespace fluensia::skins

namespace fluensia::skins::motion {
inline constexpr Way hover{.13f, ease::cssOut}, chosen{.135f, ease::cssOut}, title{.105f, ease::cssOut}, crumb{.155f, ease::cssOut};
inline constexpr Way enlarge{.141f, ease::cssOut}, shrink{.165f, ease::cssOut}, column{.175f, ease::cssOut}, cardIn{.367f, ease::css}, partIn{.314f, ease::cssOut};
// Another page: its cards come row after row (from the fourth row on all at once), in a row one card after the other; the rows of the
// filter before them. Titles and the like fade over a little after the old cards are gone
inline constexpr float rowFirst[]{.2f, .36f, .49f, .56f}, cardEvery = .03f, filterFirst = .105f, later = .033f;
// the pictures on the cards of a weapon that was opened: the first one, every further one after the one before
inline constexpr float pictureFirst = .55f, pictureEvery = .035f;
// the whole page is opened: it fades in as every page does (Turn in ui/arrival.hpp), its parts one after another
inline constexpr float pageIn = .286f, partFirst = .035f, partEvery = .028f;
inline constexpr float personOut = .143f, personIn = .05f, personWait = .25f;     // an agent goes, comes, and the time between
} // namespace fluensia::skins::motion
