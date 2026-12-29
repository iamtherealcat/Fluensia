#pragma once
#include "../settings/content.hpp"
#include "gpu.hpp"

// The page Мир: a grid with the maps, and beside it how the chosen one looks: sky, light, fog, things. A map without a setting of its
// own follows "Глобально".
namespace fluensia {
class World {
public:
    World();
    bool Start(Gpu& gpu, Context& ctx);
    void Draw(const Canvas& c, float age);                  // origin: the upper left corner of the window; age: seconds since the page was opened
    void Command(const std::vector<std::string>& words);    // world pick 3 | world scroll 120
    std::vector<Group>& Groups() { return places[size_t(chosen)].groups; }      // the rows of the chosen map, for the search

private:
    struct Place {
        std::string name;
        int picture = -1;                                   // of Art::Map
        std::vector<Group> groups;
    };
    bool Own(int place) const { return place > 0 && places[size_t(place)].groups[0].rows[0].on; }
    void Tile(const Canvas& c, int index, Box b);
    void Settings(const Canvas& c, float age);
    std::vector<Place> places;
    int chosen = 8;
    float scroll = -1;                                      // of a script
};
} // namespace fluensia
