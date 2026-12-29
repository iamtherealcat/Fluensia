#pragma once
#include "base.hpp"
#include <span>

// The pixel clouds behind the windows. Three sheets of round puffs drift to the left. The skyline of a sheet stays where
// it is: a puff grows while it enters a hill and shrinks when it leaves it. All lengths are parts of the height of the sky.
namespace fluensia {
using namespace rez;

struct Puff { float x, y, r, turn, tone; }; // centre at time 0, radius, turn of the seven lobes of its outline, how much darker it is
struct Sheet {
    float speed;                            // heights per second
    float soft;                             // a puff has its full size this far below the skyline
    float law[5];                           // tone of a lit ball: ground, per radius to the right and down, what its height takes away, towards the rim
    float deep;                             // and how much darker it gets below the skyline
    std::span<const float> line;            // the skyline from the left to the right end of the sky
    std::span<const Puff> puffs;            // the later ones lie in front
    float period;                           // the row of puffs repeats after this length
};
struct Streak { float x, y, w, h, tone; };  // a thin cloud high up: its middle at time 0, half of its length and thickness, strength
struct Weather { std::span<const Sheet> sheets; std::span<const Streak> streaks; };         // the sheets: far, dark and near
extern const Weather menuSheets, launcherSheets;
inline constexpr float streakSpeed = .00375f, streakPeriod = 2.2f;

// The sky at one moment, cut into square cells. The tone of a cell is the size of the dot that is drawn in it; the outlines
// lie on a finer raster.
struct Field {
    static constexpr int mostX = 256, mostY = 176, mostFineX = 672, mostFineY = 464;
    float w = 0, h = 0, cell = 0, fine = 0; // units
    int x = 0, y = 0, fineX = 0, fineY = 0; // cells
    std::vector<uint8_t> tones, covers;     // four bytes a cell: far, dark, near, streaks
    void Paint(float width, float height, float size, double seconds, const Weather& weather = launcherSheets);
    static float Tone(uint8_t code) { return (float(code) - 1) / 100 - .5f; }       // 0: nothing there

private:
    std::vector<float> reach;               // distance to the nearest puff in radii, below 1 inside of it
};
} // namespace fluensia
