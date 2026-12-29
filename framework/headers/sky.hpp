#pragma once
#include "../settings/look.hpp"
#include "host.hpp"

// The sky behind both windows: a gradient with drifting pixel clouds in the colours of the theme.
namespace fluensia {
bool StartSky(Gpu& gpu);                        // App::Start
void StepSky(const Canvas& stage);              // the first call of App::Frame: moves the clouds and the change of a theme
bool SkyCommand(const std::vector<std::string>& words);     // lines "cmd sky ..." of a script, true when it was one

// The sky of a window in a box with rounded corners. Panes that are drawn after it show it blurred.
// point: size of one point of the sky in units of the canvas (menu 1, launcher 1.25); in the menu a thin veil lies over it
void Sky(const Canvas& c, Box b, float r, float point = 1);
// A small picture of a sky in the colours of any theme, for tiles, slides and the hero of the updates. point: size of one
// point of the sky, shift: which part is seen, in points of a scene of 980 x 640
void SmallSky(const Canvas& c, Box b, float r, int theme, float point = 1, ImVec2 shift = {});
// The plain gradient around the windows in the recording; only after "cmd sky outside 1", for comparisons
void Outside(const Canvas& stage);

// for the panes: the blurred picture of what lies behind a box
struct Behind { ImTextureID texture = 0; ImVec2 from{}, to{}; int tile = -1; };
Behind Blurred(const Canvas& c, Box b);         // over the last Sky
Behind BlurredGradient();                       // of the plain gradient behind the window of the launcher
// a part of an earlier picture blurred once more, for glass on glass. part: its box in the earlier one from 0 to 1,
// w and h: its size in units, change: what the glass between them does with a colour (kind: a number for that)
Behind BlurredAgain(const Behind& of, Box part, float w, float h, float sigma, uint64_t kind, const std::function<ImVec4(ImVec4)>& change);
} // namespace fluensia
