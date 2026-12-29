#pragma once
#include "../headers/canvas.hpp"

// What the pages of the menu show: groups of rows. A row carries its own values and states, src/ui/rows.* draws them.
namespace fluensia {
using namespace rez;

struct Bind {
    std::string key;                    // "M4", "Shift"; empty: none
    int mode = 0;                       // 0 hold, 1 toggle
    bool listed = false;                // stands in the window "Клавиши" over the game
};
struct Stop { float at = 0; Color color; };
struct Paint {                          // one colour or a gradient
    bool linear = false;
    std::vector<Stop> stops{{0, Color::From(white)}, {1, Color::From(white)}};
    static Paint Of(ImU32 color) { Paint p; p.stops = {{0, Color::From(color)}, {1, Color::From(color)}}; return p; }
    ImU32 First() const { return stops.empty() ? white : stops[0].color.Pack(); }
};

struct Row {
    // Toggle: a switch. Slide: number and dotted track. Link: grey value with an arrow that opens a list. Select: the same in a
    // filled box. Segment: words or icons side by side. Press: a button with a text. Act: a button with an icon. Swatch: only a
    // colour. Plain: nothing at the right end, the page draws it itself.
    enum Kind { Toggle, Slide, Link, Select, Segment, Press, Act, Swatch, Plain } kind = Toggle;
    std::string label;
    const Shape* icon = nullptr;        // before the label; without one the label begins at the left edge
    std::string hint;                   // tooltip
    bool on = false;
    float value = 0, min = 0, max = 100, step = 1;
    int digits = 0;
    std::string unit;                   // "%", "°", "мс", "м"
    std::vector<std::string> options;
    std::vector<const Shape*> icons;    // Segment: pictures instead of words
    float wide = 0;                     // Segment: width of the whole bar, 0: by its words
    int choice = 0;
    bool several = false;               // Link: more than one option can be chosen, `many` has one bit for each
    unsigned many = 0;
    std::string text;                   // Link: shown instead of the option; Press: on the button
    bool painted = false;               // has a colour
    Paint paint;
    bool keys = false;                  // has a key bind
    Bind bind;
    std::vector<Row> sub;               // behind the gear
    bool gear = false, dots = false;    // the button before the switch: gear or three points
    const Shape* act = nullptr;         // Act: its picture
    bool rest = false;                  // drawn like a row that is off, although nothing is switched
    bool dead = false;                  // dimmed and takes no input (the page sets it)
    std::string needs;                  // label of a switch of the same page: while it is off, this row is dead
    bool plain = false;                 // no warning when it differs from the configuration
    bool pressed = false;               // Press, Act and Link without options: was clicked in this frame
    std::function<void(const Canvas&, ImGuiID, Box)> open;      // Link without options: opens the small window that belongs to it, below the box
    struct Start { float value = 0; bool on = false, set = false; int choice = 0; unsigned many = 0; Paint paint; } start;     // of the loaded configuration

    Row& Hint(std::string t) { hint = std::move(t); return *this; }
    Row& Tint(ImU32 color) { painted = true, paint = Paint::Of(color); return *this; }
    Row& Key(std::string key = "", int mode = 0) { keys = true, bind = {std::move(key), mode}; return *this; }
    Row& Listed() { bind.listed = true; return *this; }
    Row& Gear(std::vector<Row> rows = {}) { gear = true, sub = std::move(rows); return *this; }
    Row& Dots(std::vector<Row> rows = {}) { dots = true, sub = std::move(rows); return *this; }
    Row& Rest() { rest = true; return *this; }
    Row& Needs(std::string label_) { needs = std::move(label_); return *this; }
    Row& Wide(float total) { wide = total; return *this; }
    Row& Same() { plain = true; return *this; }
    bool Changed() const { return !plain && start.set && (kind == Toggle ? on != start.on : kind == Slide && value != start.value); }
    void Keep() {                       // the values of this moment are the saved ones
        start = {value, on, true, choice, many, paint};
        for (auto& r : sub) r.Keep();
    }
    void Back() {                       // to the saved ones
        if (start.set) value = start.value, on = start.on, choice = start.choice, many = start.many, paint = start.paint;
        for (auto& r : sub) r.Back();
    }
};
inline Row Toggle(const Shape* icon, std::string label, bool on = false) { Row r; r.icon = icon, r.label = std::move(label), r.on = on; return r; }
inline Row Slide(const Shape* icon, std::string label, float value, float min, float max, std::string unit = "", float step = 1, int digits = 0) {
    Row r;
    r.kind = Row::Slide, r.icon = icon, r.label = std::move(label), r.value = value, r.min = min, r.max = max, r.unit = std::move(unit), r.step = step, r.digits = digits;
    return r;
}
inline Row Choose(Row::Kind kind, const Shape* icon, std::string label, int choice, std::vector<std::string> options) {
    Row r;
    r.kind = kind, r.icon = icon, r.label = std::move(label), r.choice = choice, r.options = std::move(options);
    return r;
}
inline Row Link(const Shape* icon, std::string label, int choice, std::vector<std::string> options) { return Choose(Row::Link, icon, std::move(label), choice, std::move(options)); }
inline Row Select(const Shape* icon, std::string label, int choice, std::vector<std::string> options) { return Choose(Row::Select, icon, std::move(label), choice, std::move(options)); }
inline Row Segment(const Shape* icon, std::string label, int choice, std::vector<std::string> options) { return Choose(Row::Segment, icon, std::move(label), choice, std::move(options)); }
inline Row Several(const Shape* icon, std::string label, unsigned many, std::vector<std::string> options) {
    Row r = Choose(Row::Link, icon, std::move(label), 0, std::move(options));
    r.several = true, r.many = many;
    return r;
}
inline Row Leads(const Shape* icon, std::string label, std::string text) { Row r = Choose(Row::Link, icon, std::move(label), 0, {}); r.text = std::move(text); return r; }     // opens something of the page
inline Row Press(const Shape* icon, std::string label, std::string text) { Row r = Choose(Row::Press, icon, std::move(label), 0, {}); r.text = std::move(text); return r; }
inline Row Act(const Shape* icon, std::string label, const Shape* act) { Row r = Choose(Row::Act, icon, std::move(label), 0, {}); r.act = act; return r; }
inline Row Swatch(const Shape* icon, std::string label, ImU32 color) { Row r = Choose(Row::Swatch, icon, std::move(label), 0, {}); r.Tint(color); return r; }

struct Group {
    std::string title;
    std::vector<Row> rows;
    std::vector<const Shape*> tools;    // small buttons at the right of the title
    int column = 0;                     // 0 left, 1 right
    int tool = -1;                      // the one that was clicked in this frame
    float head = 0;                     // free space above the rows, for something that the page draws itself
};
struct Tab { std::string title; const Shape* icon = nullptr; std::vector<Group> groups; };
struct Page {
    std::string title;
    const Shape *icon = nullptr, *chosen = nullptr;     // in the sidebar
    int section = 0;                    // a line stands between the sections of the sidebar
    std::vector<Tab> tabs;              // one without a title: the page has no tabs
    int tab = 0;
};
enum PageId { pLegit, pRage, pAntiaim, pPlayers, pWorld, pView, pScreen, pSkins, pMisc, pRules, pConfigs, pMenu, pageCount };
std::vector<Page> Pages();
} // namespace fluensia
