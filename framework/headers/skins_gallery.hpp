#pragma once
#include "finish.hpp"

// The pictures of the weapons on the cards of the page Скины. Each is drawn once from the 3D model with its skin, a little larger than it
// is shown, and kept. They are made one after another when their card is seen for the first time.
namespace fluensia {
class Gallery {
public:
    static constexpr float w = 105.33f, h = 79;                         // units of the menu, the part of the card with the picture
    bool Start(Gpu& gpu, Armory& armory);
    Scene& Stage() { return scene; }                                    // to be given to Armory::Start
    // The picture of a skin of `all`, premultiplied; 0: it is not there yet, then it is made soon. loaded: 0 to 1, it fades in
    ImTextureID Get(const Collection& all, Pick pick, float& loaded);
    ImTextureID Charm(int number);                                      // a square; made at once
    // once per frame after all calls of Get. scale: pixels per unit; now: everything that was asked for is made now
    void Step(const Collection& all, float scale, float dt, bool now);
    // The page was changed: what nobody asks for any more is not made. The new ones: seconds until the first, then between two; 0: a few in every frame
    void Forget(float first, float every);

private:
    struct Card { Target target; float age = 0; int used = 0; };
    static constexpr int most = 160;                                    // pictures that are kept
    static constexpr float fade = .16f;                                 // seconds
    static constexpr int atOnce = 3;                                    // in a frame
    Gpu* gpu = nullptr;
    Armory* armory = nullptr;
    Scene scene;
    std::map<std::pair<int, int>, Card> cards;                          // by weapon and skin
    std::map<int, Target> charms;
    std::vector<std::pair<int, int>> wanted;
    float wait = 0, every = 0, made = 0;                                // made: the scale of the pictures
    int step = 0;
    bool Draw(const Weapon& weapon, const Skin* skin, Card& card, float scale);
};
} // namespace fluensia
