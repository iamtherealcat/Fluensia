#include "../headers/posters.hpp"
#include "../headers/host.hpp"
#include "../data/posters_ids.h"

namespace fluensia {
namespace {
constexpr int upright[]{POSTER_SOLDIER, POSTER_MECHANIC, POSTER_HEROES, POSTER_STRANGER}, wide[]{WIDE_SCREEN, WIDE_TIMER};
constexpr int firstWide = 5;                            // the pictures before it are portraits and skies of other parts
ImTextureID posters[std::size(upright)]{}, slides[std::size(wide)]{};
} // namespace

bool LoadPosters(Gpu& gpu) {
    bool all = true;
    for (size_t i = 0; i < std::size(upright); ++i) all &= (posters[i] = gpu.Load(Resource(upright[i]))) != 0;
    for (size_t i = 0; i < std::size(wide); ++i) all &= (slides[i] = gpu.Load(Resource(wide[i]))) != 0;
    return all;
}
ImTextureID Poster(int game) { return game >= 0 && game < int(std::size(posters)) ? posters[game] : 0; }
ImTextureID Featured(int i) { return i >= firstWide && i - firstWide < int(std::size(slides)) ? slides[i - firstWide] : 0; }
} // namespace fluensia
