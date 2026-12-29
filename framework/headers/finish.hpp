#pragma once
#include "../settings/skins.hpp"
#include "scene.hpp"
#include <future>
#include <map>

// The weapons of the page Скины in 3D: their models, and what a skin does with the surface (resources/shaders/skins_finish.hlsl).
// Axes of the models: the muzzle or the tip of the blade towards -x, up +y, metres; the origin lies in the middle of the grip.
namespace fluensia {
// where the light comes from: towards the lamps, seen from the weapon
struct Lamps {
    Vec3 key{-.35f, .95f, .75f}, back{.75f, .55f, -.8f};
    float power = 1.55f, backPower = .75f, around = 1;
};

class Armory {
public:
    struct Thing {
        Model model;
        std::vector<Vec3> hull;                                         // its outermost points: to fit it into a picture
    };
    // Once: makes the shader for the scenes, which are created already. That takes a second or two and is done beside the program, so
    // that nobody waits for it at the start; nothing can be drawn before Ready. The program may be closed meanwhile: gpu must live
    // longer than the armory
    void Start(Gpu& gpu, std::initializer_list<Scene*> scenes);
    bool Ready(bool wait);
    ImTextureID Noise() const;                                          // of the patterns, for shaders of the same scenes; there when it is ready
    const Thing* Get(std::string_view model);                           // read when it is asked for first; null: there is none
    // skin: null: as the weapon comes; dress: what the user has changed on it, may be null
    void Draw(Scene& scene, const Weapon& weapon, const Skin* skin, const Dress* dress, const Matrix& place, const Lamps& lamps, const Pose* pose = nullptr);
    void Draw(Scene& scene, const Model& model, const Matrix& place, const Lamps& lamps, const Pose* pose = nullptr);       // with its own look

private:
    Gpu* gpu = nullptr;
    std::vector<Scene*> scenes;
    std::vector<int> shaders;                                           // of these scenes
    std::future<bool> work;
    bool ready = false;
    std::map<std::string, std::unique_ptr<Thing>, std::less<>> things;
    int Shader(const Scene& scene) const;
};

// The same surface for scenes of other pages: the shader of one skin for a scene, -1 on failure, and the material of a part of its
// weapon. skin: as the interface shows it, "AWP | Dragon Lore". It has its own light and does not need Light::On
int AddFinish(Gpu& gpu, Scene& scene, std::string_view skin);
Material Coated(int shader, std::string_view skin, const Model::Part& part, const Lamps& lamps = {});
} // namespace fluensia
