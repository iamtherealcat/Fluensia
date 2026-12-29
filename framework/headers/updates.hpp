#pragma once
#include "gpu.hpp"
#include "launcher_controls.hpp"

// "Обновления" of the launcher: the notes of one version and the history of all.
namespace fluensia {
struct Release;

class UpdatesPage {
public:
    bool Start(Gpu& gpu, Context& ctx);
    void Draw(const Canvas& c, float age);
    bool Command(const std::vector<std::string>& words);        // "updates ..." of a script
private:
    struct Row {
        int slot = 0;                           // its place among the rows that are shown
        float away = 0;                         // seconds since a filter hid it; 0: it is shown
    };
    std::vector<Row> rows;
    int shown = 0, before = 0;                  // the version on the left side, and the one that was there last
    bool fresh = false;                         // the version has just been changed
    float fromHalf = 0, fromEnd = 2;            // where its picture and the end of its description come from
    int kind = 0;                               // chosen filter, 0: all
    float jump = 0;                             // the script wants the list of changes to stand there
    bool jumps = false;

    void Notes(const Canvas& c);
    void Changes(const Canvas& c, const Release& r, Box view, float offset);
    void Version(const Canvas& c);
    void History(const Canvas& c);
    void Entry(const Canvas& c, int number, bool travels);
};
} // namespace fluensia
