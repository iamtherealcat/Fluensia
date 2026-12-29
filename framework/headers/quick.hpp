#pragma once
#include "launcher_controls.hpp"

// The search of the launcher, behind its capsule and Ctrl+K: a field over the window and below it the places that fit. It only
// says what was chosen, the launcher goes there.
namespace fluensia {
struct Destination {
    enum Kind { Page, Game, Setting, Addition, Help, kinds };
    Kind kind;
    int index;                                  // of the page, the game, the row or the addition
    std::string name, about, more;              // more: other words that find it
};
// a row of the page Настройки: where it stands when nothing is scrolled, and whether it scrolls at all
struct SettingRow {
    const char *name, *about, *more;
    Box box;
    bool scrolls;
};
extern const std::vector<SettingRow> settingRows;

class QuickSearch {
public:
    void Open();
    void Draw(const Canvas& c);
    bool open = false;
    const Destination* chosen = nullptr;        // the launcher takes it and sets it back
private:
    struct Entry { const Destination* place; float y; };        // y: in the list
    void Find();
    void Field(const Canvas& c);
    void List(const Canvas& c, Box card);
    void Row(const Canvas& c, const Destination& p, float on);
    void Keys(const Canvas& c, Box view);

    std::string words, asked;                   // in the field; what the list was made for
    std::vector<Entry> entries;
    std::vector<std::pair<const char*, float>> heads;           // of the groups, with their place
    float tall = 0;                             // height of the list
    int at = 0;                                 // the entry that Enter opens
    int caret = 0;                              // characters before it
    float still = 0;                            // seconds since it moved
    bool fresh = false;                         // it was opened in this frame
};
} // namespace fluensia
