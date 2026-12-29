#include "../headers/skins_gallery.hpp"

namespace fluensia {
namespace {
constexpr float finer = 1.6f;            // pixels of a picture for each one on the screen
// How the things lie in their pictures: turned about the upright axis (the muzzle comes nearer), tipped forward, turned in the picture;
// how far the eye is away, in lengths of the thing; the space they take and where its middle lies, in units; exact: the height is a
// goal as well: the model is stretched or pressed a little for it, up to a sixth
struct Lay { float yaw, tip, roll, away, w, h, x = 0, y = 0; bool exact = false; };
constexpr float degree = pi / 180;
// knives point to the upper left corner, all of them equally steep: the bent ones are turned less or more for that
struct Knife { std::string_view model; float roll, w; };
constexpr Knife knives[]{{"bayonet", 26, 94}, {"bowie", 24, 93}, {"butterfly", 29.5f, 93}, {"classic", 30, 90}, {"falchion", 15.5f, 90}, {"flip", 32, 79}, {"gut", 26.5f, 88},
                         {"huntsman", 25.5f, 98}, {"karambit", 29, 93}, {"kukri", 37.5f, 94}, {"m9", 28, 93}, {"navaja", 31, 86}};
// the guns as they lie in the recording; those it does not show lie like the ones of their kind
struct Gun { std::string_view model; Lay lay; };
constexpr Gun guns[]{
    {"glock", {27, 4, 2.4f, 2.4f, 71, 49.4f, -3, -1.6f, true}}, {"cz75", {27, 4, 1.5f, 2.4f, 75.9f, 59, -4.6f, 1.3f, true}}, {"deagle", {27, 4, -1, 2.4f, 67.6f, 44.2f, -1.5f, -1.7f, true}},
    {"usp", {27, 4, 3.3f, 2.4f, 87.5f, 36.7f, 1.6f, -2.1f, true}}, {"ssg", {32, 6, -5.5f, 1.6f, 95.5f, 33.3f, -.6f, -5.2f, true}}, {"awm", {32, 6, -3.5f, 1.6f, 95.8f, 28.5f, -2.5f, -5.2f, true}},
    {"ump45", {30, 4, 0, 1.7f, 91.2f, 58, -3, -.3f, true}}, {"galil", {27, 5, -4.5f, 1.7f, 98, 45, -1.6f, .6f, true}}, {"ak", {27, 5, -4.5f, 1.7f, 98, 42, -1.6f, .6f}},
    {"m4", {27, 5, -4.5f, 1.7f, 98, 45, -1.6f, .6f}}, {"m4long", {27, 5, -4.5f, 1.7f, 98, 45, -1.6f, .6f}}, {"m60", {27, 5, -3, 1.7f, 100, 48, -1, 0}}, {"mp9", {30, 4, 0, 1.7f, 86, 58, -3, 0}},
    {"duals", {27, 4, 0, 2.4f, 80, 58, -2, 0}}};
Lay LayOf(const Weapon& w, float length) {
    if (const auto g = std::ranges::find(guns, std::string_view(w.model), &Gun::model); g != std::end(guns)) return g->lay;
    if (w.kind == Kind::Knife) {
        const auto k = std::ranges::find(knives, std::string_view(w.model), &Knife::model);
        return {-8, 12, k == std::end(knives) ? -30 : -k->roll, 5, k == std::end(knives) ? 92 : k->w, 72, 0, -2.5f};
    }
    if (w.kind == Kind::Pistol) return {27, 4, 2, 2.4f, 72, 52, -2, -1};
    return {28, 5, -3, 1.7f, length > 1 ? 102.f : length > .8f ? 98.f : 91.f, 62, -2, 0};
}
} // namespace

bool Gallery::Start(Gpu& g, Armory& a) {
    gpu = &g, armory = &a;
    return scene.Create(g);
}
ImTextureID Gallery::Get(const Collection&, Pick p, float& loaded) {
    const std::pair key{p.weapon, p.skin};
    const auto it = cards.find(key);
    if (it == cards.end()) {
        if (std::ranges::find(wanted, key) == wanted.end()) wanted.push_back(key);
        return loaded = 0, ImTextureID{};
    }
    it->second.used = step;
    loaded = smooth(it->second.age / fade);
    return reinterpret_cast<ImTextureID>(it->second.target.picture.Get());
}
void Gallery::Forget(float first, float every_) { wanted.clear(), wait = first, every = every_; }
void Gallery::Step(const Collection& all, float scale, float dt, bool now) {
    step++;
    if (std::abs(scale - made) > .01f) cards.clear(), made = scale;     // the window has another size
    for (auto& [key, card] : cards) card.age += dt;
    wait -= dt;
    for (int n = 0; !wanted.empty() && (now || (wait <= 0 && n < atOnce)); n++) {
        const auto key = wanted.front();
        wanted.erase(wanted.begin());
        const Weapon& weapon = all.weapons[size_t(key.first)];
        Card card;
        card.age = now ? 9.f : 0, card.used = step;
        if (Draw(weapon, key.second < 0 ? nullptr : &weapon.skins[size_t(key.second)], card, scale)) cards[key] = std::move(card);
        wait += every;
    }
    if (wanted.empty()) wait = std::max(wait, 0.f);
    while (int(cards.size()) > most) cards.erase(std::ranges::min_element(cards, {}, [](const auto& c) { return c.second.used; }));
}
ImTextureID Gallery::Charm(int n) {
    const auto it = charms.find(n);
    if (it != charms.end()) return reinterpret_cast<ImTextureID>(it->second.picture.Get());
    const Armory::Thing* thing = armory->Ready(false) ? armory->Get("charm " + std::to_string(n)) : nullptr;
    if (!thing) return 0;
    Camera eye;
    eye.eye = {0, -.019f, .3f}, eye.at = {0, -.019f, 0}, eye.fov = 2 * std::atan(.023f / .3f), eye.near_ = .02f, eye.far_ = 2;
    if (!scene.Begin(112, 112, eye, 0, {0, 0, 0, 0})) return 0;
    armory->Draw(scene, thing->model, Matrix::Turn({0, 1, 0}, -.35f), {});
    scene.End();
    return scene.Copy(charms[n]) ? reinterpret_cast<ImTextureID>(charms[n].picture.Get()) : 0;
}
bool Gallery::Draw(const Weapon& weapon, const Skin* skin, Card& card, float scale) {
    const Armory::Thing* thing = armory->Get(weapon.model);
    if (!thing) return false;
    const Model& model = thing->model;
    const float length = model.high.x - model.low.x;
    const Lay lay = LayOf(weapon, length);
    const Matrix turn = Matrix::Move((model.low + model.high) * -.5f) * Matrix::Turn({0, 1, 0}, lay.yaw * degree) * Matrix::Turn({1, 0, 0}, lay.tip * degree), roll = Matrix::Turn({0, 0, 1}, lay.roll * degree);
    const float wide = std::ceil(w * scale * finer), high = std::ceil(h * scale * finer);
    Camera eye;
    eye.fov = .3f, eye.near_ = .05f, eye.far_ = 50, eye.eye = {0, 0, length * lay.away}, eye.at = {0, 0, 0};
    // it is moved and the lens made longer or shorter until its outline fills the space
    Vec3 move;
    Matrix place;
    float tall = 1;
    for (int round = 0; round < 6; round++) {
        place = turn * Matrix::Scale({1, tall, 1}) * roll * Matrix::Move(move);
        ImVec2 low{1e9f, 1e9f}, top{-1e9f, -1e9f};
        for (const Vec3& p : thing->hull) {
            const Vec3 q = eye.Project(place.Point(p), wide, high);
            low = {std::min(low.x, q.x), std::min(low.y, q.y)}, top = {std::max(top.x, q.x), std::max(top.y, q.y)};
        }
        const float unit_ = 2 * eye.eye.z * std::tan(eye.fov / 2) / high, across = lay.w * scale * finer / (top.x - low.x), up = lay.h * scale * finer / (top.y - low.y);
        const float more = lay.exact ? across : std::min(across, up);
        if (lay.exact) tall = std::clamp(tall * up / across, .86f, 1.16f);
        move = move + Vec3{(wide / 2 + lay.x * scale * finer - (low.x + top.x) / 2) * unit_, ((low.y + top.y) / 2 - high / 2 - lay.y * scale * finer) * unit_, 0};
        eye.fov = 2 * std::atan(std::tan(eye.fov / 2) / more);
    }
    if (!scene.Begin(UINT(wide), UINT(high), eye, 0, {0, 0, 0, 0})) return false;
    armory->Draw(scene, weapon, skin, nullptr, place, {});
    scene.End();
    return scene.Copy(card.target);
}
} // namespace fluensia
