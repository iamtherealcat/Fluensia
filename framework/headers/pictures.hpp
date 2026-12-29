#pragma once
#include "gpu.hpp"
#include <string_view>

// The small own pictures of the launcher and the menu. A picture is read when it is asked
// for the first time, and every further call reads one of the others ahead, so that no page has to wait.
namespace fluensia {
enum class Art {
    Portrait,       // square: agents and weapons of the workshop, in the order of the list there
    Ground,         // the same far out of focus, for the sides of a wide box that shows a portrait in its middle
    Theme,          // 97:70, the tiles of the page Меню: День, Закат, Ночь, Моно
    Map,            // 16:9, the places of the page Мир without Глобально and Main Menu: Mirage, Dust II, Inferno ...
    Agent,          // * 4:3, the cards of the page Агент and of the list on the page Игроки
    Avatar,         // square, shown round
    Skin,           // * 4:3, the sixteen pairs of gloves, "Driver Gloves | Black Tie" ...: the weapons are rendered from their models
    Sticker,        // * square: graffiti, pyramid, fish, mushroom, paper
};
bool LoadPictures(rez::Gpu& gpu);                   // once, in App::Start
ImTextureID Picture(Art kind, int number);          // for Canvas::Image; those marked * lie on clear ground, premultiplied, for Canvas::Picture. 0: there is none
int PictureOf(Art kind, std::string_view name);     // the number by the name the interface shows, "Sport Gloves" alone gives the first pair of them; -1: none
} // namespace fluensia
