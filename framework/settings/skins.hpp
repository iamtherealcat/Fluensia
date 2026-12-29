#pragma once
#include "content.hpp"
#include <map>
#include <optional>

// What the page Скины shows: weapons with their skins, the loadout of both sides, agents. Everything is sample data.
namespace fluensia {
using namespace rez;

enum Rarity { rStock, rGrey, rLight, rBlue, rPurple, rMagenta, rRed, rarityCount };
struct RarityLook {
    const char* name;
    ImU32 mark;                         // the small square and the line under the preview
    ImU32 from, to;                     // of the card, from the upper left to the lower right corner
};
extern const RarityLook rarities[rarityCount];

// The pattern of a surface, drawn by resources/shaders/skins_finish.hlsl
enum class Pattern {
    Plain, Fade, Flame, Marble, Hardened, Camo, Digital, Mesh, Web, Tiger, Damascus, Rust, Slaughter, Layers, Bricks, Scales, Lore, Rings,
    Flowers, Shards, Lattice, Race, Comic, Skulls, Scroll, Grooves, Spine, Dots, Notes, Lines, Clear, Beast,
    Blocks, Pearl, Sport, Embers, Pelt, Patches, Grain, Claws, patternCount
};
struct Finish {
    Pattern pattern = Pattern::Plain;
    std::array<unsigned, 4> color{0x55585c, 0x55585c, 0x55585c, 0x55585c};
    unsigned grip = 0;                  // the second parts (frame, grip, magazine, handle): 0 the pattern as well, else this colour
    unsigned steel = 0;                 // barrel and small parts: 0 as they are, 1 the pattern as well, else this colour
    float scale = 1;                    // size of the pattern
    float rough = .42f, metal = .15f;
    bool turned = false;                // the pattern lies on the second parts and the main ones have the colour `grip`
    bool bare = false;                  // the weapon as it comes
    unsigned rubber = 0;                // sights, floor plate, trigger: 0 as they are, 1 the pattern, else this colour
};

struct Skin {
    std::string name;
    Rarity rarity = rBlue;
    std::string source;                 // collection or case
    Finish finish;
    std::optional<Finish> held;         // in the hands, when it looks different there
};
enum class Kind { Gun, Pistol, Knife, Gloves, Agent };
struct Weapon {
    std::string name;
    const char* model = "";             // of scene/armory
    Kind kind = Kind::Gun;
    int hold = 0;                       // how the hands take it, of scene/hands
    std::vector<Skin> skins;            // in the order of the alphabet
};
// The page of an agent: a figure of the row "Модель" or one of the collection
struct Fighter {
    std::string name;
    Rarity rarity = rRed;
    std::string badge;
    bool model = false;                 // can be turned; the others stand still
    bool game = false;                  // the figure of the game itself: he looks like the agent of the collection that is put on
};

// What the user can change on every skin
struct Dress {
    std::string name;
    int seed = 1;
    std::array<Paint, 4> paint{Paint::Of(hex(0xC8A33E)), Paint::Of(hex(0x8D1F21)), Paint::Of(hex(0x2C2B30)), Paint::Of(hex(0xE9E9E4))};
    unsigned painted = 0;               // a bit for each colour that was changed: only these replace the ones of the skin
    float wear = .06f;
    int track = 0;                      // StatTrak: none, grows, a number that stays
    int count = 0;                      // of the counter
    std::array<int, 5> stickers{-1, -1, -1, -1, -1};
    int charm = -1;
    bool hidden = false;                // the stickers are only seen in their slots, until one is changed
};
struct WearStep { const char *code, *name; float to; ImU32 color; };
extern const WearStep wearSteps[5];
int StepOf(float wear);

struct Pick { int weapon = -1, skin = -1; };        // a skin of a weapon; skin -1: as it comes
struct TileGroup { std::string title; int picture = 0; std::vector<int> weapons; };      // picture: 0 knife to 5 shotgun

// The whole collection and what is chosen in it
struct Collection {
    std::vector<Weapon> weapons;
    std::vector<Fighter> agents;
    std::vector<int> knives, gloves;                // the models of the pages Нож and Перчатки
    std::vector<TileGroup> groups[2];               // of the sides T and CT; the knife, the gloves and the agent stand in the first one
    std::map<std::pair<int, int>, Dress> dresses;   // by weapon and skin
    std::vector<int> worn[2];                       // by weapon: the skin that is put on, -1 none
    int knife[2]{}, glove[2]{}, agent[2]{}, figure[2]{};            // the model that is put on; agent: of the collection, figure: of the row "Модель"

    Collection();
    int Find(std::string_view weapon) const;
    int FindSkin(int weapon, std::string_view skin) const;
    int AgentOf(int side) const { return agents[size_t(figure[side])].game ? agent[side] : figure[side]; }     // who is seen
    Dress& Wear(Pick p) { return dresses[{p.weapon, p.skin}]; }
};
inline constexpr int stickerCount = 5, charmCount = 4;
extern const char* const stickerNames[stickerCount];
extern const char* const charmNames[charmCount];
} // namespace fluensia
