#pragma once
#include "look.hpp"

// Transitions of the menu window as seconds and curve, springs as response and damping; fitted to the frames of the reference
//. Without "Анимации" of the launcher all of them jump.
namespace fluensia::motion {
using namespace rez;
struct Pace {
    float seconds;
    Bezier curve;
    operator Way() const { return {look.motion ? seconds : 0, curve}; }
};
struct Swing {                          // response in seconds, part of the critical damping
    float r, part;
    float Stiffness() const { const float w = 2 * pi / r; return w * w; }
    float Damping() const { return 4 * pi * part / r; }
};
inline float Swung(const Canvas& c, ImGuiID id, float goal, const Swing& s) {
    if (!look.motion) c.ctx->springs[id] = {goal, 0, goal};
    return c.Bounce(id, goal, s.Stiffness(), s.Damping());
}

inline constexpr Pace hover{.125f, ease::cssOut}, enter{.141f, ease::cssOut}, leave{.155f, ease::cssOut};   // under the pointer; entry of the sidebar that is chosen, that is left
inline constexpr Pace tab{.131f, ease::cssOut}, sheet{.12f, ease::cssOut};          // a tab, the groups below it
inline constexpr Pace flip{.14f, ease::cssOut}, dim{.19f, ease::cssOut};            // words of a row that is switched, a row that cannot be used
inline constexpr Pace press{.067f, ease::cssOut};                                   // a control that is held gets smaller
inline constexpr Pace lead{.078f, {.57f, 1.04f, .25f, .55f}}, trail{.215f, {.17f, .76f, .2f, .46f}}, knob{.193f, ease::cssOut};    // the front end of the knob of a switch, the end behind it, its colour
inline constexpr float ticking = 11 / 60.f;                                         // the squares of a check box
inline constexpr Pace design{.2f, {.215f, .61f, .355f, 1}};                                // "Переключатели": the old look goes, the new one comes
inline constexpr Pace turn{.123f, ease::cssOut};                                    // arrow of a list
inline constexpr Swing segment{.317f, .848f};
inline constexpr Pace swap{.217f, ease::css};                                       // while the mark slides, the old one fades out and the new one in
inline constexpr float glide = 18, grip = 13;                                       // 1 / s: a slider that was let go; its thumb while it is held
inline constexpr Pace take{.045f, ease::inOut};                                     // the thumb comes to a press beside it
inline constexpr float hintWait = .46f;
inline constexpr Pace hint{.106f, ease::cssOut};
inline constexpr Way pop{.134f, ease::cssOut}, rise{.2f, ease::inOut}, paint{.106f, ease::cssOut};        // a small window, the chat, the colour picker
inline constexpr float popOut = .1f;
inline constexpr Pace gone{.113f, ease::cssOut};                                    // the old page
inline constexpr float late = 1.5f / 60;                                            // the groups of the new one start this much after its title
// the window comes in, after it the groups of its page
inline constexpr Pace window{.36f, ease::cssOut}, settle{.15f, ease::cssOut};         // opacity and size, the way from below
inline constexpr float groupsLate = 11.8f / 60;
// "Поверх экрана" makes the window anew: on: it is gone for a while and then gets bright quickly; off: the old one goes out of focus over the new one
inline constexpr float away = 12 / 60.f, bright = 4 / 60.f, kept = 15 / 60.f, haze = 5.5f;
inline constexpr Pace old{.185f, {.16f, 1, .3f, 1}};
} // namespace fluensia::motion
