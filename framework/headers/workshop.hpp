#pragma once
#include "gpu.hpp"
#include "launcher_controls.hpp"

// "Мастерская" of the launcher. The canvas of all launcher pages has its origin at the corner of the window and points
// as units (window 1000 x 700); a page draws everything below the header (x 84 to 972, y 80 to 672).
namespace fluensia {
struct Addition;

class WorkshopPage {
public:
    bool Start(Gpu& gpu, Context& ctx);
    void Draw(const Canvas& c, float age);      // age: seconds since the sidebar has opened the page
    bool Command(const std::vector<std::string>& words);        // "workshop ..." of a script
private:
    struct Item {
        bool owned = false, liked = false;
        float work = -1;                        // seconds since "Установить"; -1: nothing is loaded
        int slot = 0;                           // its place among the cards that are shown
        float away = 0;                         // seconds since a filter hid it; 0: it is shown
    };
    std::vector<Item> items;
    int game = 0, kind = 0;                     // chosen filters, 0: all
    bool free = false;
    int place = 0;                              // the featured slide in the middle, counted on without an end
    float rest = 0;                             // seconds since the carousel moved
    int shown = 0;                              // the addition in the panel
    bool open = false, fresh = false;           // fresh: it was opened in this frame, its text starts at the top
    float jump = -1;                            // the script wants the list to stand there

    bool Fits(const Addition& a) const;         // to the filters
    void Show(int item);
    void Slides(const Canvas& c);
    void Slide(const Canvas& c, int item, float beside);
    void Filters(const Canvas& c);
    void Kinds(const Canvas& c, float width);
    void Cards(const Canvas& c);
    void Card(const Canvas& c, int item);
    void Details(const Canvas& c);
    void Panel(const Canvas& c);
    void Install(const Canvas& c, Item& item, const Addition& a);
};
} // namespace fluensia
