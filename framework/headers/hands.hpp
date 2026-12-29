#pragma once
#include "finish.hpp"

// The first person of the preview: two arms hold the chosen weapon before the eye. It comes up and is looked at from all sides, over and
// over, every weapon in its own way. The movements hold the bones of the arms and, where it has moving parts, those of the weapon.
//
//   hands.Take(pick);                              // once per frame: what is chosen
//   hands.Step(all, dt, false);
//   hands.Draw(all, w, h, 0);                      // then hands.Picture() with the opacity hands.Seen()
namespace fluensia {
class Hands {
public:
    bool Start(Gpu& gpu, Armory& armory);           // false with gpu.error set
    Scene& Stage() { return scene; }                // to be given to Armory::Start
    // Another weapon comes up when it is loaded, the one that is seen goes at once; another skin appears on the same weapon without a
    // break in its movement
    void Take(Pick pick);
    void Again();                                   // the view is made anew: it is empty until the weapon is loaded once more
    void Resume(float seconds);                     // the chosen weapon is there at once, its movement goes on from here
    float At() const { return at; }
    void Step(const Collection& all, float dt, bool atOnce);
    void Draw(const Collection& all, UINT w, UINT h, float lower);      // lower: all of it stands lower, in heights of the picture
    ImTextureID Picture() const { return scene.Picture(); }
    float Seen() const;                             // 0 to 1
    bool Keep(Target& to) const { return scene.Copy(to); }
    // for comparisons: a moment of the movement, negative: it goes on; how long the next weapon loads and where its movement begins
    void Moment(float seconds) { moment = seconds; }
    void Next(float seconds, float from) { nextWait = seconds, nextFrom = from; }
    void Wear(const Finish* gloves) { worn = gloves; }                  // the gloves in the colours of this skin, null: their own

    // what the user does with the view
    void Turn(float right, float down);             // radians
    void Rest() { if (!alone) aim = {}; }           // let go: hands turn back
    void Zoom(float steps);                         // one step nearer, negative: farther away
    void ZoomStep() { zoomTo = zoomTo > 2 ? 1 : std::max(1.f, zoomTo) * 1.42f; }          // two steps, then back
    bool Zoomed() const { return zoomTo > 1.05f; }
    bool alone = false;                             // the weapon without the hands, it turns by itself
    bool sleeves = false;                           // long ones on both arms

private:
    struct Clip { Motion come, show, comeParts, showParts; };   // it comes up once, then the other one goes round; the parts of the weapon
    Gpu* gpu = nullptr;
    Armory* armory = nullptr;
    Scene scene;
    Model arms;
    int look = -1, sticker = -1;                    // materials
    std::map<int, Clip> clips;                      // by the resource of the first part
    Pick wanted, held;                              // held: what is seen, no weapon at first
    float wait = 0, age = 0, at = 0, gone = 0;      // seconds until the wanted one is loaded, since it is seen, of its movement, since another one is wanted
    float moment = -1, nextWait = -1, nextFrom = 0;
    const Finish* worn = nullptr;
    ImVec2 turned{}, aim{};
    float zoom = 1, zoomTo = 1, spin = 0;
    const Clip& ClipOf(const Weapon& weapon);
    ImVec2 hang{}, pull{};                          // the charm swings behind the weapon: angles, how fast they change
    Vec3 hangs{};                                   // where it was in the last frame
    void DrawArms(const Pose& pose, const Matrix& swing, Vec3 left);      // left: how far the left arm reaches to another place
    void DrawStickers(const Weapon& weapon, const Dress& dress, const Matrix& place, const Pose* parts);
    void DrawCharm(int charm, const Armory::Thing& weapon, const Matrix& place, float size);
    float since = 0;                                // seconds of this frame
};
} // namespace fluensia
