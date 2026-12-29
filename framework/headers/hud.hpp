#pragma once
#include "../settings/content.hpp"

// The preview of the page Экран: the small windows over the game as the rows of the pages switch them. The values in it move in a loop.
namespace fluensia {
class Hud {
public:
    static constexpr float width = 740, height = 280;
    // pages: their rows say what is seen; keys: functions with a key, for the window "Клавиши"
    void Draw(const Canvas& c, Box card, const std::vector<Page>& pages, const std::vector<const Row*>& keys);
    float clock = 0;                            // seconds in the loop

private:
    void Mark(const Canvas& c, const Row& own);
    void Keys(const Canvas& c, const Row& own, const std::vector<const Row*>& keys);
    void Watchers(const Canvas& c, const Row& own);
    void Log(const Canvas& c, const Row& own);
    void Notes(const Canvas& c, const Row& own);
    void Warnings(const Canvas& c, const Row& own);
    void Bomb(const Canvas& c, const Row& own);
    void Radar(const Canvas& c, const Row& own, float room);
    void Arrows(const Canvas& c, const Row& own);
    void Cross(const Canvas& c, const Row& own);
};
} // namespace fluensia
