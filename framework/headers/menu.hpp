#pragma once
#include <array>
#include "../settings/content.hpp"
#include "../settings/look.hpp"
#include "configs.hpp"
#include "finder.hpp"
#include "hud.hpp"
#include "players.hpp"
#include "skins.hpp"
#include "world.hpp"

// The window of the game menu: sidebar, head, tabs, the pages made of rows; the pages Игроки, Мир, Скины and Конфиги draw themselves.
namespace fluensia {
class Menu {
public:
    Menu();
    bool Start(Gpu& gpu, Context& ctx);
    void Draw(const Canvas& stage);             // units of the stage: pixels at 100 % display scale
    bool Command(const std::vector<std::string>& words);        // lines of a script, true when it was one of the menu
    void Open(int page, int tab = -1);
    void Show();                                // the window comes in, as after the start of a game
    void Place(ImVec2 stage);                   // in the middle of the monitor, called when it may have changed
    Row* Find(std::string_view path);           // "Легит/Общее/Наведение/Аимбот"; a page without tabs leaves the tab out
    void Keep();                                // the values of this moment are those of the configuration
    void Revert();                              // back to them
    float Pixels() const { return scale * 36 / 35.f; }          // per unit

    Box window{239.143f, 109.02f, 1260, 822.857f};             // on the stage
    float scale = 1.25f;                        // "Масштаб меню"
    int page = pLegit;
    bool close = false;
    bool fixed = false;                         // the script of the comparison keeps the window where it is
    std::vector<Page> pages = Pages();
    std::string search;

private:
    static constexpr int found = pageCount;     // the results of the search take the place of a page
    static constexpr float opened = 9;          // seconds after which every transition is over

    void Sidebar(const Canvas& c);
    void Top(const Canvas& c, int index);       // title and tabs
    void Sheet(const Canvas& c, int index, float age);
    void Tabs(const Canvas& c, Page& p);
    void Groups(const Canvas& c, Page& p, int tab, float age);
    void Results(const Canvas& c, float age);
    std::vector<Shelf> Shelves();
    template <class Each> void Rows(Each each);                 // every row of every page

    // the page Меню
    void Follow();                              // its rows show how the program looks, also when something else changed it
    void Apply();                               // and what was changed there becomes true
    std::array<double, 14> States() const;      // everything these rows change
    std::array<double, 14> applied{};           // as it was after the last picture
    void Tiles(const Canvas& c, float x, float y);
    void OpenChat(const Canvas& c, ImGuiID id, Box b);
    void OpenAbout(const Canvas& c, ImGuiID id, Box b);
    void OpenProfile(const Canvas& c, ImGuiID id, Box b);

    Players players;
    World world;
    Configs configs;
    Skins skins;
    Hud hud;
    Look first;                                 // as the launcher left it, for "Сбросить вид"
    std::vector<Hit> hits;
    std::string asked;                          // the words `hits` belong to
    int shownPage = pLegit, before = -1;        // the page that is seen, the one that goes
    float whole = 0, age = 0, shown = 0;        // seconds since the page as a whole, its groups and the window began to come in
    float going = 0, turned = 9;                // since the old page began to go, since a tab was chosen
    bool above = false;                         // the new page stands above the old one in the sidebar
    int tabBefore = 0;
    bool moving = false;
    Box held{};
    ImVec2 from{}, placed{};
    float building = -1;                        // seconds since "Поверх экрана" was switched, below 0: nothing happens
    float remade = opened;                      // and since the window was made anew
    bool wantBlack = false;
    struct Line { std::string who, when, text; };
    std::vector<Line> chat;
    std::string message;
    float scrollTo = -1;                        // of a script
};
} // namespace fluensia
