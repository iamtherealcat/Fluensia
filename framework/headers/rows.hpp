#pragma once
#include "controls.hpp"

// Groups of rows: title, card, rows with lines between them. Every page is made of them.
namespace fluensia {
inline constexpr float rowH = 40, cardPad = 4, cardGap = 45, titleUp = 17.1f, columnW = 364, columnL = 224, columnR = 600;

float CardHeight(const Group& g);                   // of the card alone
inline Box CardArea(float x, float y, float w, float h) { return {x, y - 28, w, h + 28}; }      // with its title
// the card has its upper edge at y, its title stands above it; returns the height of the card
float DrawGroup(const Canvas& c, float x, float y, Group& g, float w = columnW);
// one row alone: x and w are those of its card, y is the middle of the row; narrow: as in the windows behind a gear
void DrawRow(const Canvas& c, ImGuiID id, float x, float y, float w, Row& row, bool narrow = false);
} // namespace fluensia
