#pragma once
#include "host.hpp"
#include "../settings/look.hpp"
#include "canvas.hpp"
#include "launcher_icons.hpp"

// Text roles, colours and controls of the launcher. Unit: one point of its window of 1000 x 700.
namespace fluensia {
namespace lnc { using namespace icon; }         // lnc::gear, on a grid of 24; sizes as in the reference: 14, 16, 18, 20

inline float launcherScale = 36 / 35.f;         // pixels per point at 100 % display scale; the text is made for it

// text roles: weight (bold 700, semi 600, text 500) and size
namespace type {
enum Role {
    bold30 = 40, bold22, bold17, bold15, bold14, bold13, bold12, semi15, semi14, semi13, semi12, semi11,
    text15, text14, text13, text12, text11, text115, text105, mono13, mono13semi, mono12, mono11, digits12, last
};
}
void LauncherFonts(FontSet& f);                 // called in App::Fonts
bool LauncherShaders(Gpu& gpu);

// colours that stay the same in every theme; the accent is look.tone, text on it look.ink
namespace ink {
constexpr ImU32 t1 = hex(0xffffff, .98f), t2 = hex(0xffffff, .55f), t3 = hex(0xffffff, .35f);
constexpr ImU32 onAccent = hex(0x18181b), onAccent2 = hex(0x18181b, .55f), solid = hex(0x18181b), error = hex(0xe98a8b), warn = hex(0xedc57a);
constexpr ImU32 w(float a) { return hex(0xffffff, a); }
constexpr ImU32 k(float a) { return hex(0x000000, a); }
}
ImU32 Brighter(ImU32 accent);                   // the accent under the pointer

// text with its baseline at y
float Line(const Canvas& c, float x, float y, std::string_view text, ImU32 color, int role, float align = 0);
void Icon(const Canvas& c, float x, float y, const Shape& shape, ImU32 color, float size, float stroke = 1);     // where it is, not on the next pixel
// text in the middle of a box or a row: y is the middle
float Centred(const Canvas& c, float x, float y, std::string_view text, ImU32 color, int role, float align = 0);

// Words that change in place: the old ones fade out while the new ones fade in. draw(canvas, words)
template <class Draw> void Swap(const Canvas& c, ImGuiID id, std::string_view words, const Way& way, Draw draw) {
    const ImGuiID last = sub(id, 1), move = sub(id, 2);
    auto& texts = c.ctx->texts;
    const auto found = texts.try_emplace(id, words);
    std::string& now = found.first->second;
    if (!found.second && now != words) {
        const std::string before = now;
        now = words, texts[last] = before, c.Put(move, 0);
    }
    const float p = c.Go(move, 1, look.motion ? way : Way{0, ease::cssOut});
    if (p < 1) draw(c.Fade(1 - p), std::string_view(texts[last]));
    draw(p < 1 ? c.Fade(p) : c, words);
}

enum class Tone { Accent, Neutral };
// A capsule with a centred text; icon left of it. progress 0 to 1: what it says is going on, the left part is lit; -1: a normal button
bool Capsule(const Canvas& c, ImGuiID id, Box b, std::string_view text, const Shape* icon = nullptr, Tone tone = Tone::Accent, bool on = true, float progress = -1);
// a round button of white .085 with an icon
bool Round(const Canvas& c, ImGuiID id, float x, float y, float size, const Shape& icon, float iconSize, ImU32 fill = ink::w(.085f));
// Parts side by side on a track of 32, the chosen one lies on a lighter plate that slides. They are as wide as their words, or
// all the same when the box is wider than that. `glass`: the track is glass
bool Segments(const Canvas& c, ImGuiID id, Box b, std::span<const std::string_view> parts, int& chosen, bool glass = false);
float SegmentsWidth(const Canvas& c, std::span<const std::string_view> parts);
bool Toggle(const Canvas& c, ImGuiID id, float x, float y, bool& on);          // 40 x 24
float Chip(const Canvas& c, float x, float y, std::string_view text, ImU32 color = ink::t2, ImU32 fill = ink::w(.06f));   // 20 high; returns its width
// how far something is, 0 to 1: a white capsule in which dots drift; time: seconds since it began
void Bar(const Canvas& c, Box b, float part, float time);
// a percentage that ends at x, baseline at y; the digits that change blur past. late: so much higher the sign still stands
void Percent(const Canvas& c, ImGuiID id, float x, float y, int value, ImU32 color, int role = type::mono13, float late = 0);

void Haze(const Canvas& c, float amount);              // the whole window out of focus, for what lies behind a dialog. amount: 0 to 1
void Cover(const Canvas& c, Box b, float r);           // glass of what floats over a page: a hint, the card of a start
void DeepPane(const Canvas& c, Box b, float r);        // the dark side of the sign-in, a second glass over the one of the window

// the line at the lower edge of the window; a new text replaces the one that is shown
void ShowToast(Context& ctx, std::string text, const Shape* icon = nullptr);
void HideToast();
void DrawToast(const Canvas& c, float lift);    // lift: points above its place, when something else stands there
} // namespace fluensia
