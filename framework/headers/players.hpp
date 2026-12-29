#pragma once
#include "../settings/content.hpp"
#include "gpu.hpp"
#include "figure.hpp"

// The page Игроки: rows for boxes, names and colours of the players, and beside them a man who shows at once what is switched on.
namespace fluensia {
class Players {
public:
    std::vector<Group> groups;                              // the rows of the left column
    int lead = -1;                                          // the page the user asks for ("Сменить в скинах"); the menu opens it and sets -1

    Players();
    bool Start(Gpu& gpu, Context& ctx);
    void Draw(const Canvas& c, float age);                  // origin: the upper left corner of the window; age: seconds since the page was opened
    void Command(const std::vector<std::string>& words);    // players scroll 40 | turn 30 | agent 1 | large 1 | chooser 1

private:
    void Preview(const Canvas& c, Box card, bool large);
    void Overlay(const Canvas& c, Box view, float zoom, float shown);
    void Chooser(Canvas& c, Popup& me);
    void AgentCard(const Canvas& c, int index, Box b, float loaded);
    float Sideways(const Canvas& c, Box view, float end);
    void Wear(int index);
    Row& At(int group, int row) { return groups[size_t(group)].rows[size_t(row)]; }
    Figure figure;
    Row spin;
    int agent = 1, side = 0;                                // side: 0 T, 1 CT
    float yaw = 0;                                          // radians
    float wait = 1.13f, load = 0;                           // seconds until the figure is there; since it is
    float painted = 0;                                      // how long a figure has been shown in one colour: the first time takes a moment
    bool large = false, choosing = false;
    float scroll = -1;                                      // of a script
    float strip = 0;                                        // how far the row of models has been moved
    std::vector<ImTextureID> portraits;                     // of the agents without a picture
    UINT portraitW = 0;
};
} // namespace fluensia
