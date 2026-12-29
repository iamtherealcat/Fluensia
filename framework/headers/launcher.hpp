#pragma once
#include "account.hpp"
#include "games.hpp"
#include "help.hpp"
#include "quick.hpp"
#include "settings.hpp"
#include "signin.hpp"
#include "updates.hpp"
#include "workshop.hpp"

// The launcher window: frame, sidebar and header around the pages, the change between the sign-in and the pages, what lies over
// all of them. Unit of everything inside: one point of its window of 1000 x 700.
namespace fluensia {
class Launcher {
public:
    static constexpr float width = 1000, height = 700, scale = 36 / 35.f;       // scale: pixels per point as in the recording; launcherScale is the present one
    enum Page { Games, Workshop, Updates, Account, Settings, pageCount };

    bool Start(Gpu& gpu, Context& ctx);
    void Draw(const Canvas& stage);             // units of the stage: pixels at 100 % display scale
    void Command(const std::vector<std::string>& words);
    void Open(Page to);
    void Back();                                // the window is there again after a game has run

    Box window{349.714f, 180, width * scale, height * scale};  // on the stage
    bool open = true;                           // false: a game was started, the menu takes over
    double left = 0;                            // seconds since it closed
    bool close = false, minimize = false;       // the buttons were pressed; the program does it
private:
    void Place(const Canvas& stage);
    void View(const Canvas& c, bool pages, float seconds);      // the whole window with the sign-in or with the pages
    void Sidebar(const Canvas& c);
    void Header(const Canvas& c, bool pages);
    void Show(const Canvas& c, Page which, float seconds);
    void Enter(bool pages);
    void Go(const Destination& to);             // what the search has found

    SignIn door;
    GamesPage library;
    WorkshopPage workshop;
    UpdatesPage updates;
    AccountPage account;
    SettingsPage settings;
    Help help;
    QuickSearch quick;
    bool inside = false;                        // signed in
    float since = 9;                            // seconds since that changed
    Page page = Games, before = Games;
    float age = 9, gone = 9;                    // seconds since the page was opened; since the one before was left
    Box found;                                  // a row of the page Настройки that the search has opened
    float pointing = -1;                        // seconds since then
    bool moved = false, wide = false;           // the user has moved the window; it is enlarged
    ImVec2 screen{};
};
} // namespace fluensia
