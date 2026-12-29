#pragma once

// Choices of the page Меню that other pages follow; the look itself is in config/look.hpp.
namespace fluensia {
inline float espScale = 1;              // "Масштаб ESP": texts beside the players
inline float windowScale = 1.1f;        // "Масштаб окон": the small windows over the game
enum Units { uAuto, uMetres, uFeet, uUnits };
inline int units = uAuto;               // "Единицы" of distances

struct Distance { int number; const char* unit; };
inline Distance In(float metres) {      // the distance in the chosen unit
    if (units == uFeet) return {int(metres * 3.281f + .5f), "фт"};
    if (units == uUnits) return {int(metres * 39.37f + .5f), "u"};
    return {int(metres + .5f), "м"};
}
} // namespace fluensia
