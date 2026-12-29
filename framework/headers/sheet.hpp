#pragma once
#include "../settings/look.hpp"
#include "launcher_controls.hpp"

// What lies in the middle of the launcher over its window: the help and the search. The window behind goes out of focus; the
// cards grow a little when they come and shrink when they go.
namespace fluensia {
template <class Draw> void Sheet(const Canvas& c, bool open, const Draw& draw) {
    constexpr Box window{0, 0, 1000, 700};
    const auto way = [](float seconds) { return Way{look.motion ? seconds : 0, ease::cssOut}; };
    const float behind = c.Go(c.Id("behind"), open, way(open ? .225f : .183f));
    const float seen = c.Go(c.Id("seen"), open, way(open ? .246f : .2f));
    if (behind <= 0 && seen <= 0) return;
    Haze(c, behind);
    const bool still = seen >= 1;
    if (!still) c.Begin();
    draw((still ? c : c.Moving()).Dead(!open));
    if (!still) c.End({.box = window, .opacity = seen, .scale = open ? .96f + .04f * seen : .98f + .02f * seen, .pivot = window.Center()});
}
// one of its cards
inline void SheetCard(const Canvas& c, Box b) { c.Shadow(b, 20, 29, ink::k(.41f), {0, 12.5f}), c.Fill(b, alpha(hex(0x212123), .7f), 20); }
} // namespace fluensia
