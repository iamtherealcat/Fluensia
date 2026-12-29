#pragma once
#include "host.hpp"
#include "../settings/workshop_motion.hpp"
#include "launcher_controls.hpp"
#include "launcher_icons.hpp"

// What only the pages Мастерская, Обновления, Аккаунт and Настройки of the launcher need.
namespace fluensia {
namespace type {
enum PageRole { text135 = 140, text20, heavy26, bold36, text56, mono127 };       // weight and size, as in launcher_controls.hpp
}
void WorkshopFonts(FontSet& f);                 // called in App::Fonts
bool WorkshopShaders(Gpu& gpu);                 // each of the pages calls it when it starts

namespace lnc::icon {
extern const Shape map;                         // of the kind "Тема карты"
extern const Shape back, next;                  // of the carousel: they stand a little outside the middle of their buttons
extern const Shape cloud, sound, heart, heartFilled;       // the recording never shows these
extern const Shape signOut, percent;
}

// Draws a group as one picture while it fades or moves, so that its parts do not shine through each other
template <class Draw> void AsOne(const Canvas& c, Box b, float opacity, ImVec2 shift, float scale, const Draw& draw) {
    if (opacity <= 0) return;
    if (opacity >= 1 && shift.x == 0 && shift.y == 0 && scale == 1) return draw(c);
    c.Begin();
    Canvas whole = c;
    whole.opacity = 1;
    draw(whole);
    c.End({.box = b.Grow(24), .opacity = opacity, .scale = scale, .pivot = b.Center(), .shift = shift});
}
// A block of a page that opens. order: 0, 1 or 2; after: seconds until it begins to rise
template <class Draw> void Rising(const Canvas& c, Box b, float age, int order, float after, const Draw& draw) {
    if (!look.motion || age > after + 1) return draw(c);
    const auto& way = glide::rise[order];
    const float t = age - after, seen = glide::appear.curve((t - way.late) / glide::appear.seconds);
    AsOne(c.Dead(seen < .5f), b, seen, {0, way.way * (1 - way.spring.At(t))}, 1, draw);
}

// A small sky that stands still. `whole` is the size of its scene, the box shows the part that begins at `from`; without them the
// scene is as large as the box. cell: side of a cell of the clouds
void StillSky(const Canvas& c, Box b, float r, const Palette& colors, float cell, ImVec2 whole = {}, ImVec2 from = {});
// The same canvas, a little smaller about the middle of the box while the control `id` is held down
Canvas Held(const Canvas& c, ImGuiID id, Box b);
// Round bubbles that drift to the right through a filled bar; speed in points a second
void Bubbles(const Canvas& c, ImGuiID id, Box filled, ImU32 color, float speed);
// Glass over the page itself, for a panel that lies on it: a wide blur of what Keep(c, 18) has kept, with nothing from beyond the page
void Frosted(const Canvas& c, Box b, float r, Box page);
// The same for a card that passes over others: it looks like a Pane, but shows what was drawn so far
void PaneOver(const Canvas& c, Box b, float r);
// The same for a small label on a picture
void Tag(const Canvas& c, Box b, float r, Box picture);
// A bar with a knob. The knob follows the pointer freely, `part` (0 to 1) is where it rests; returns true while it is dragged and
// gives the place of the pointer in `at`
bool Track(const Canvas& c, ImGuiID id, Box bar, float part, float& at);
// A number with words, its baseline at y. When it changes, every digit and every word that is another one now rolls over, character by
// character from the left: the old one goes away small and blurred, the new one comes from the other side. Returns the width
float Roll(const Canvas& c, ImGuiID id, float x, float y, std::string_view text, ImU32 color, int role, const glide::Rolling& way = glide::rollWords);
// No last line of a text holds a single word: like in the original it takes one more from the line above
std::vector<std::string> Balanced(std::vector<std::string> lines);
// A text in a mono face whose bullets are large dots; its baseline at y
void Masked(const Canvas& c, float x, float y, std::string_view text, ImU32 color, int role);
// Two lines beside a control: what it is, with its baseline at y, and what it does
void Label(const Canvas& c, float x, float y, std::string_view title, std::string_view about);
} // namespace fluensia
