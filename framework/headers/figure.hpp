#pragma once
#include "scene.hpp"
#include <list>
#include <string_view>

// A person with a rifle on a clear ground: the picture, and where joints and body are seen in it. For the previews of the pages
// Игроки and Скины › Агент.
namespace fluensia {
using namespace rez;

struct Dye { std::string_view part; ImU32 color; int kind = 0; };       // a part of the clothes in another colour or of another kind
struct Agent {
    enum Shelf { T, CT, Models, Elsewhere };                // where the page Игроки lists him; elsewhere: only on the page Скины
    std::string_view name;
    Shelf shelf;
    enum Tier { Blue, Purple, Magenta, Red } tier;          // how rare: colour of his card
    int model;                                              // resource
    std::string_view wears;                                 // groups of parts of this model, "mask darryl legs"; empty: everything
    std::span<const Dye> dyes;
};
std::span<const Agent> Agents();
int AgentNamed(std::string_view name);                      // its number in Agents(), -1: unknown

class Figure {
public:
    enum Joint { Head, Neck, Spine1, Spine2, Spine3, Pelvis, ShoulderR, ElbowR, HandR, ShoulderL, ElbowL, HandL, HipR, KneeR, FootR, HipL, KneeL, FootL, jointCount };
    struct Paint {
        ImU32 body = 0, gun = 0, hands = 0;                 // seen in one colour instead of the look; 0: as it is
        int material = 0;                                   // of the body: flat, metal, glow
        float cover = 1;                                    // how much of the look is covered
    };

    static constexpr float w = 364, h = 499;                // the space of the preview in units of the menu
    bool Start(Gpu& gpu);
    // yaw: radians, positive turns the front to the right of the viewer. A picture that is wider than w : h shows more at both sides
    void Draw(UINT pixelsW, UINT pixelsH, int agent, float yaw, float seconds, const Paint& paint = {});
    ImTextureID Picture() const { return scene.Picture(); }
    // where things are seen, in units of a picture of w x h
    ImVec2 joint[jointCount]{}, corner[8]{};                // corner: of the space he takes, bit 0 to his left, bit 1 up, bit 2 ahead
    Box box;                                                // around him without the rifle

    // A small picture for a card, kept until the size changes; draw it before the figure of the same frame
    ImTextureID Portrait(int agent, UINT pixelsW, UINT pixelsH);

private:
    struct Layer { int part; float kind, more; Color color; };
    struct Wardrobe { int id = 0; Model model; };
    struct Outfit {                                         // what an agent wears
        const Wardrobe* from = nullptr;
        std::vector<Layer> layers;
        std::vector<Vertex> hull;                           // the outermost points at every bone, to see how much space he takes
        Target portrait;
    };
    const Outfit* Dress(int agent);                         // null: the model cannot be read
    void Body(const Outfit& o, const Pose& pose, const Matrix& place, const Light& light, const Paint& paint);

    Gpu* gpu = nullptr;
    Scene scene;
    std::list<Wardrobe> wardrobes;
    std::vector<Outfit> outfits;
    Model rifle;
    Motion stance, idle;
    int surface = -1;
};
} // namespace fluensia
