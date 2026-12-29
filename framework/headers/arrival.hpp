#pragma once
#include "../settings/look.hpp"
#include "canvas.hpp"

// Parts of the window that are drawn into a layer: a page that comes in (as a whole it gets sharp, inside it the groups start
// one after another) and a control that is held.
namespace fluensia {
using namespace rez;

struct Arrival : Canvas {
    struct State { float shown, blur, scale; ImVec2 shift; };
    Arrival(const Canvas& c, Box b, const State& s) : Canvas(c), box(b), state(s), open((s.shown < 1 || s.scale != 1) && look.motion && c.ctx->gpu) {
        if (open) c.Begin();
    }
    ~Arrival() {
        if (!open) return;
        const Canvas& c = *this;
        c.End({.box = box.Grow(12), .opacity = state.shown, .blur = state.blur, .scale = state.scale, .pivot = box.Center(), .shift = state.shift});
    }
    Arrival(const Arrival&) = delete;
    Arrival& operator=(const Arrival&) = delete;

private:
    Box box;
    State state;
    bool open;
};

// Everything of a page, title and tabs too: it slides in from the side where its entry lies in the sidebar, seen from the old one.
struct Turn : Arrival {
    Turn(const Canvas& c, float age, bool above, Box b) : Arrival(c, b, At(age, above)) {}

private:
    static State At(float t, bool above) {
        const float left = 1 - ease::cssOut(unit(t / .286f)), way = 11 * (1 - ease::cssOut(unit(t / .15f)));
        return {1 - left, 6.4f * left, 1, {0, above ? -way : way}};
    }
};

// A group, title and card: it fades in, rises and grows. place: 0 for the group that starts first; age: seconds since the page was opened
struct Part : Arrival {
    Part(const Canvas& c, int place, float age, Box b) : Arrival(c, b, At(age - float(place) * .039f)) {}

private:
    static State At(float t) {
        const float left = 1 - ease::cssOut(unit(t / .3f));
        return {1 - left, 0, 1 - .04f * left, {0, 5.9f * left}};
    }
};
} // namespace fluensia
