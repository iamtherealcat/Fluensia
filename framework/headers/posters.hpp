#pragma once
#include "base.hpp"

namespace rez { struct Gpu; }

// The painted pictures of the launcher.
namespace fluensia {
using namespace rez;
bool LoadPosters(Gpu& gpu);             // once in App::Start; false when a picture is missing
// upright 2:3: 0 Counter-Strike 2, 1 Valorant, 2 Dota 2, 3 Call of Duty
ImTextureID Poster(int game);
// wide 3:1, for the large box of the workshop's detail panel, cut at both sides there: 5 the clean screen, 6 the bomb timer
ImTextureID Featured(int i);
} // namespace fluensia
