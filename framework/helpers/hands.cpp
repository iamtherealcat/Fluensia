#include "../headers/hands.hpp"
#include "../headers/host.hpp"
#include "../data/skins_ids.h"
#include "../headers/skins_places.hpp"
#include "../headers/pictures.hpp"
#include <cstring>

namespace fluensia {
namespace {
constexpr float degree = pi / 180, lens = 61 * degree;
constexpr float loading = .45f, coating = .17f, fade = .06f, leave = .15f;      // seconds: a new weapon, another skin of it, until it is seen fully, until the old one is gone
constexpr float settle = .09f;                                  // how fast the view follows the mouse
constexpr Lamps lamps;
// The movements by the model of the weapon
struct Movement {
    std::string_view model;
    int come, show;
    float size = 1;                                             // of the weapon: beside pistols and knives the hands are larger than life
    Vec3 fore{};                                                // where the left hand holds it, metres
    std::string_view others;                                    // these are held in the same way
};
constexpr Movement movements[]{
    {"butterfly", MOVE_BUTTERFLY_COME, MOVE_BUTTERFLY_SHOW}, {"falchion", MOVE_FALCHION_COME, MOVE_FALCHION_SHOW},
    {"glock", MOVE_GLOCK_COME, MOVE_GLOCK_SHOW, .68f}, {"deagle", MOVE_DEAGLE_COME, MOVE_DEAGLE_SHOW, .68f, {}, "r8"},
    {"awm", MOVE_AWM_COME, MOVE_AWM_SHOW, 1, {-.436f, .028f, 0}, "ssg g3sg1 scar20"}, {"ump45", MOVE_UMP45_COME, MOVE_UMP45_SHOW, 1, {-.246f, .010f, 0}, "mac10 mp7 mp9 p90 aug"},
    {"galil", MOVE_GALIL_COME, MOVE_GALIL_SHOW, 1, {-.340f, .049f, 0}}};
const Movement& Of(const Weapon& w) {
    for (const auto& m : movements) if (m.model == w.model || m.others.find(w.model) != std::string_view::npos) return m;
    return movements[w.kind == Kind::Knife ? 1 : w.kind == Kind::Pistol ? 2 : 6];
}
float Kind_(std::string_view part) {                            // of shaders/skins_arms.hlsl; the parts of the right arm end in ".001"
    part = part.substr(0, part.find('.'));
    return part == "glove" ? 1.f : part == "palm" ? 2.f : part == "cuff" ? 3.f : part == "gold" || part == "button" ? 4.f : part == "dial" ? 5.f : part == "sleeve" ? 6.f : 0.f;
}
// The movement of the arms; behind it in the same file may stand that of the bones of the weapon: a bolt, the handles of a folding knife
void Both(Motion& arms, Motion& parts, std::span<const std::byte> file) {
    uint32_t head[3]{};
    if (file.size() < 16) return;
    std::memcpy(head, file.data(), sizeof head);
    const size_t first = std::min(file.size(), 16 + size_t(head[1]) * (32 + size_t(head[2]) * sizeof(Joint)));
    Load(arms, file.first(first));
    if (file.size() > first) Load(parts, file.subspan(first));
}
} // namespace

bool Hands::Start(Gpu& g, Armory& a) {
    gpu = &g, armory = &a;
    if (!scene.Create(g) || (look = scene.AddMaterial("skins arms", ResourceText(SHADER_SKIN_ARMS))) < 0 || (sticker = scene.AddMaterial("skins sticker", ResourceText(SHADER_SKIN_STICKER))) < 0) return false;
    if (!scene.Load(arms, Resource(MODEL_SKIN_ARMS)) || arms.Find("weapon") < 0) return g.error = "the arms of the preview cannot be read", false;
    return true;
}
const Hands::Clip& Hands::ClipOf(const Weapon& weapon) {
    const Movement& m = Of(weapon);
    Clip& c = clips[m.come];
    if (c.show.keys.empty()) Both(c.come, c.comeParts, Resource(m.come)), Both(c.show, c.showParts, Resource(m.show));
    return c;
}
void Hands::Take(Pick p) {
    if (p.weapon != wanted.weapon) wait = nextWait >= 0 ? nextWait : loading;
    else if (p.skin != wanted.skin) wait = std::max(wait, coating);
    wanted = p;
}
void Hands::Again() { held = {}, wait = nextWait >= 0 ? nextWait : loading, turned = aim = {}, zoomTo = 1; }
void Hands::Resume(float seconds) { held = wanted, age = 1, at = seconds, gone = wait = 0, turned = aim = {}, zoom = zoomTo = 1; }
void Hands::Turn(float right, float down) { aim.x += right, aim.y = std::clamp(aim.y + down, alone ? -1.4f : -.5f, alone ? 1.4f : .5f); }
void Hands::Zoom(float steps) { zoomTo = std::clamp(zoomTo * std::exp(steps * .22f), .7f, 3.f); }
float Hands::Seen() const { return held.weapon < 0 ? 0 : unit(age / fade) * (1 - ease::cssOut(unit(gone / leave))); }
void Hands::Step(const Collection& all, float dt, bool atOnce) {
    age += dt, wait -= dt, at += dt, since = dt;
    gone = held.weapon >= 0 && held.weapon != wanted.weapon ? gone + dt : 0;
    if (alone) spin += dt * 15 * degree;
    const float k = 1 - std::exp(-dt / settle);
    turned.x += (aim.x - turned.x) * k, turned.y += (aim.y - turned.y) * k, zoom += (zoomTo - zoom) * k;
    if (wanted.weapon < 0 || (wait > 0 && !atOnce)) return;
    if (held.weapon != wanted.weapon) {
        ClipOf(all.weapons[size_t(wanted.weapon)]);
        age = atOnce ? 1.f : 0, at = nextFrom, gone = spin = 0, turned = aim = {}, zoom = zoomTo = 1;
        nextWait = -1, nextFrom = 0;
    }
    held = wanted;
}
void Hands::DrawArms(const Pose& pose, const Matrix& swing, Vec3 left) {
    const Matrix other = Matrix::Move(left) * swing;
    for (const auto& part : arms.parts) {
        const bool right = std::string_view(part.name).find('.') != std::string_view::npos;
        const float kind = Kind_(part.name);
        if (kind == 6 && !sleeves) continue;
        Material m;
        m.shader = look, m.texture[0] = armory->Noise();
        m.Set(0, part.look[0], part.look[1], part.look[2], part.look[3]).Set(1, part.look[4], kind, worn ? 1.f + float(worn->pattern) : 0, worn ? worn->scale : 1);
        if (worn) for (int i = 0; i < 3; i++) m.Set(2 + i, hex(worn->color[size_t(i)]));
        m.Set(5, lamps.key.x, lamps.key.y, lamps.key.z, lamps.power).Set(6, lamps.back.x, lamps.back.y, lamps.back.z, lamps.backPower);
        scene.Draw(part.mesh, m, right ? swing : other, pose.skin);
    }
}
void Hands::DrawStickers(const Weapon& weapon, const Dress& dress, const Matrix& place, const Pose* parts) {
    const auto places = std::ranges::find(stickerPlaces, std::string_view(weapon.model), [](const StickerPlaces& p) { return std::string_view(p.model); });
    const Armory::Thing* thing = armory->Get(weapon.model);
    if (places == std::end(stickerPlaces) || !thing || dress.hidden) return;
    for (int i = 0; i < 5; i++) {
        const int n = dress.stickers[size_t(i)];
        Material m;
        m.shader = sticker, m.mode = Material::Over, m.texture[0] = n < 0 ? 0 : fluensia::Picture(Art::Sticker, n);
        if (!m.texture[0]) continue;
        const float* at_ = places->at[i];
        m.Set(0, at_[0], at_[1], at_[2] * 1.15f, 1).Set(5, lamps.key.x, lamps.key.y, lamps.key.z, lamps.power).Set(6, lamps.back.x, lamps.back.y, lamps.back.z, lamps.backPower);
        for (const auto& part : thing->model.parts)
            if (part.name.starts_with("paint") || part.name == "metal") scene.Draw(part.mesh, m, place, parts ? std::span<const Matrix>(parts->skin) : std::span<const Matrix>());
    }
}
// It hangs on a small chain and swings behind the movement of the weapon: a pendulum of its length
void Hands::DrawCharm(int charm, const Armory::Thing& weapon, const Matrix& place, float size) {
    const Armory::Thing *chain = armory->Get("chain"), *thing = armory->Get("charm " + std::to_string(charm));
    const int mark = weapon.model.Find("charm");
    if (!chain || !thing || mark < 0) return;
    const Vec3 now = place.Point(weapon.model.bones[size_t(mark)].rest.Place());
    if (since > 0) {
        const float dt = std::min(since, .05f), long_ = .09f * size;
        Vec3 way = now - hangs;
        if (dot(way, way) > .04f) way = {};                     // another weapon
        for (auto [angle, speed, moved] : {std::tuple{&hang.x, &pull.x, way.x}, std::tuple{&hang.y, &pull.y, way.z}}) {
            *angle = std::clamp(*angle - moved / long_, -1.2f, 1.2f);
            *speed += (-110 * *angle - 5 * *speed) * dt, *angle += *speed * dt;
        }
        hangs = now, since = 0;
    }
    const Matrix hung = Matrix::Scale({size, size, size}) * Matrix::Turn({0, 0, 1}, hang.x) * Matrix::Turn({1, 0, 0}, -hang.y) * Matrix::Move(now);
    armory->Draw(scene, chain->model, hung, lamps);
    armory->Draw(scene, thing->model, Matrix::Scale({1.35f, 1.35f, 1.35f}) * Matrix::Move({0, -.054f, 0}) * hung, lamps);
}
void Hands::Draw(const Collection& all, UINT w, UINT h, float lower) {
    if (held.weapon < 0) return;
    const Weapon& weapon = all.weapons[size_t(held.weapon)];
    const Skin* skin = held.skin < 0 ? nullptr : &weapon.skins[size_t(held.skin)];
    const auto dress = all.dresses.find({held.weapon, held.skin});
    const Dress* own = dress == all.dresses.end() ? nullptr : &dress->second;
    const Clip& clip = ClipOf(weapon);
    const float time = moment >= 0 ? moment : at, first = clip.come.Seconds() - 1 / clip.come.fps;
    const auto of = [&](const Motion& come, const Motion& show) { return time < first ? come.At(time, false) : show.At(time - first); };
    const Pose pose = arms.Posed(of(clip.come, clip.show));
    const Armory::Thing* thing = armory->Get(weapon.model);
    Pose parts;
    if (const Joints own_ = of(clip.comeParts, clip.showParts); thing && Of(weapon).model == weapon.model && own_.size() == thing->model.bones.size()) parts = thing->model.Posed(own_);

    Camera eye;
    eye.eye = {}, eye.at = {0, alone ? 0 : 2 * lower * std::tan(lens / 2), -1}, eye.near_ = .02f, eye.far_ = 10, eye.fov = 2 * std::atan(std::tan(lens / 2) / zoom);
    if (!scene.Begin(w, h, eye, time, {0, 0, 0, 0})) return;
    const Pose* moved = parts.skin.empty() ? nullptr : &parts;
    if (alone && thing) {
        const Model& m = thing->model;
        const float far_ = std::max((m.high.x - m.low.x) * .72f, (m.high.y - m.low.y) * 1.5f) / std::tan(lens / 2) / 1.35f;
        const Matrix place = Matrix::Move((m.low + m.high) * -.5f) * Matrix::Turn({0, 1, 0}, spin + turned.x) * Matrix::Turn({1, 0, 0}, .12f + turned.y) * Matrix::Move({0, 0, -far_});
        armory->Draw(scene, weapon, skin, own, place, lamps);
        if (own) DrawStickers(weapon, *own, place, nullptr);
        if (own && own->charm >= 0) DrawCharm(own->charm, *thing, place, 1);
    } else {
        const float size = Of(weapon).size;
        constexpr Vec3 middle{0, -.03f, -.42f};
        const Matrix swing = Matrix::Move(middle * -1) * Matrix::Turn({0, 1, 0}, turned.x) * Matrix::Turn({1, 0, 0}, turned.y) * Matrix::Move(middle);
        const Matrix still = Matrix::Scale({size, size, size}) * pose.skin[size_t(arms.Find("weapon"))], held_ = still * swing;
        const int fore = weapon.kind == Kind::Gun && thing ? thing->model.Find("fore") : -1;
        DrawArms(pose, swing, fore < 0 ? Vec3{} : still.Point(thing->model.bones[size_t(fore)].rest.Place()) - still.Point(Of(weapon).fore));
        armory->Draw(scene, weapon, skin, own, held_, lamps, moved);
        if (own) DrawStickers(weapon, *own, held_, moved);
        if (own && own->charm >= 0 && thing) DrawCharm(own->charm, *thing, held_, size);
    }
    scene.End();
}
} // namespace fluensia
