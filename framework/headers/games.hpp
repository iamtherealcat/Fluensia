#pragma once
#include "../settings/workshop_content.hpp"
#include "gpu.hpp"
#include "launcher_controls.hpp"

// "Игры": the four games as cards, below them the chosen one with everything that is needed to start it. The start itself is a
// sequence of words and a bar; no program is looked for.
namespace fluensia {
struct GameInfo {
    const char *name, *tag, *genre, *version, *date, *ready, *state;       // ready: whether it can be started, on its card
    bool inside;                                // the menu can be drawn inside of the game, not only over it
    bool open;                                  // it can be started
    const char* title;                          // what the menu brings
    const char* points[3];
    const char *head, *text, *button;           // the column with the button
};
extern const GameInfo games[gameCount];

class GamesPage {
public:
    bool Start(Gpu& gpu);
    void Draw(const Canvas& c, float age);      // age: seconds since the page was opened
    void Progress(const Canvas& c);             // the card with the bar at the lower edge, over all pages
    void Command(const std::vector<std::string>& words);
    void Choose(int game) { chosen = std::clamp(game, 0, gameCount - 1); }
    bool Busy() const { return running >= 0; }
    bool started = false;                       // the game runs and the launcher goes; the launcher clears it
    void Quit();                                // no game runs any more
private:
    void Card(const Canvas& c, int i);
    void Details(const Canvas& c);
    void Launch(const Canvas& c, Box place);
    void Run(int game);
    void Advance(float dt);
    int chosen = gCounter;
    int mode[gameCount]{};                      // 0 inside of the game, 1 over it
    int running = -1;                           // this game is being started or runs
    float since = 0, bar = 0;                   // seconds since the start; what its bar shows
};
} // namespace fluensia
