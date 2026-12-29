#pragma once
#include "launcher_controls.hpp"

// The first page of the launcher: the key on the left, a turning row of game posters on the right. A key is only looked at for its
// length; nothing of it is kept.
namespace fluensia {
class SignIn {
public:
    void Draw(const Canvas& c);                 // everything inside the frame of the window except the window buttons
    void Command(const std::vector<std::string>& words);
    void Reset();                               // an empty form again
    bool accepted = false;                      // the key was taken: the launcher opens its pages
    float plate = 1;                            // how dark the left side is
private:
    void Form(const Canvas& c);
    void Posters(const Canvas& c);
    void Card(const Canvas& c, int game, float away);
    std::string key;
    float busy = -1;                            // seconds since the key is being looked at, -1: it is not
    bool refused = false, passed = false;       // passed: it stays as it was at that moment until Reset
    float still = 0;                            // seconds since the last key was pressed, for the caret
    int typed = 0;                              // place of the caret
    int front = 0;                              // the poster in the middle; it counts on, the games repeat
    float rest = 0;                             // seconds since the last step
};
} // namespace fluensia
