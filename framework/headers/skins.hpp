#pragma once
#include "host.hpp"
#include <memory>
#include <string>
#include <vector>

// The page "Скины" of the menu window with everything behind it: the loadout, the cards of every weapon, the agents,
// the 3D preview and the rows below it. It draws its whole content area with its own header row, scrolling and clipping.
namespace fluensia {
void SkinFonts(rez::FontSet& f);                                    // the text roles 100 to 119, called in App::Fonts

class Skins {
public:
    Skins();
    ~Skins();
    bool Start(rez::Gpu& gpu, rez::Context& ctx);                   // shaders, models and pictures; false with gpu.error set
    // c: the corner of the menu window is the origin, one unit is 9/7 pixels of the video; age: seconds since the page was opened
    void Draw(const rez::Canvas& c, float age);
    // the "skins ..." lines of a script: "scroll 120", "open Glock-18", "open knives", "pick AXIA", "agent Mint", "large 1", "age 9",
    // "time 1.5" (of the movement in the preview), "loaded 1" (nothing is made bit by bit any more), "side 1"
    void Command(const std::vector<std::string>& words);
    void Home();                                                    // back to the overview: the page is opened from the sidebar

private:
    struct State;
    std::unique_ptr<State> state;
};
} // namespace fluensia
