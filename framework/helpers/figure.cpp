#include "../headers/figure.hpp"
#include "../headers/host.hpp"
#include "../data/pages_ids.h"
#include <cstring>

namespace fluensia {
namespace {
// how a part is drawn, in shaders/figure.hlsl
enum Stuff { kPlain, kCloth, kLeather, kFur, kSkin, kHair, kKnit, kShell, kOrnament, kFlowers, kRifle };

// ---------------------------------------------------------------- who there is
constexpr Dye miami[]{{"mask.shell", hex(0xD6C4BC)}, {"mask.hair", hex(0x1E1A1C)}, {"mask.strands", hex(0x2A2427)}, {"shirt.shirt", hex(0xD9A3A0), kFlowers}, {"shirt.collar", hex(0xDFB0AC)}, {"shirt.buttons", hex(0xF1E5DF)},
                      {"braces.straps", hex(0x35363C)}, {"legs.trousers", hex(0xB9B4A8)}, {"legs.shoes", hex(0x6B4B35)}, {"hands.gloves", hex(0x26272B)}, {"hands.pads", hex(0x1B1C1F)}};
constexpr Dye voltzmann[]{{"waistcoat.vest", hex(0x43363F)}, {"waistcoat.satin", hex(0x33272F)}, {"waistcoat.tie", hex(0x7A1F2B)}, {"legs.trousers", hex(0x4A4048)}, {"legs.seams", hex(0x5C5059)}};
constexpr Dye kev[]{{"shirt.shirt", hex(0xAFBCD0)}, {"shirt.collar", hex(0xBAC6D8)}, {"waistcoat.vest", hex(0x3A3B48)}, {"waistcoat.satin", hex(0x2A2B36)}, {"waistcoat.tie", hex(0x2F3A58)}, {"legs.trousers", hex(0x3E404C)}, {"legs.seams", hex(0x50525E)}};
constexpr Dye getaway[]{{"legs.trousers", hex(0x3A3D45)}, {"legs.seams", hex(0x4B4E57)}, {"waistcoat.vest", hex(0x34363E)}};
constexpr Dye crasswater[]{{"volt.skin", hex(0x7A4630)}, {"volt.lips", hex(0x6A3A2E)}, {"volt.brows", hex(0x17130F)}, {"slick.hair", hex(0x17130F)}, {"band.cloth", hex(0x7A1E1A)}, {"tank.skin", hex(0x7E4830)}, {"tank.shirt", hex(0x5A3A2C)}, {"tank.edge", hex(0x40281F)}, {"fatigues.trousers", hex(0x3E342C)}, {"fatigues.camouflage", hex(0x352C25)}, {"fatigues.seams", hex(0x4A3F35)}, {"fatigues.shoes", hex(0x2C251F)}};
constexpr Dye romanov[]{{"rezan.jacket", hex(0x5B4636)}, {"rezan.edge", hex(0x6B5444)}, {"rezan.patch", hex(0x4C3A2D)}, {"rezan.collar", hex(0x26211E)}, {"rezan.scarf", hex(0x54252C)}, {"rezan.sweater", hex(0x54252C)}, {"rezan.trousers", hex(0x8B8472)}, {"rezan.seams", hex(0x9C9583)}};
constexpr Dye arno[]{{"volt.skin", hex(0x8E5B40)}, {"volt.lips", hex(0x7C4A3C)}, {"volt.brows", hex(0x1C1512)}, {"tank.skin", hex(0x8E5B40)}, {"cloth.cloth", hex(0x7E241E)}, {"fatigues.trousers", hex(0x5C4A38)}, {"fatigues.camouflage", hex(0x3B2F24)}};
constexpr Dye xbot[]{{"shell", hex(0xC8403C)}, {"joints", hex(0x3A1214)}};
constexpr Dye blackwolf[]{{"jacket", hex(0x35323A)}, {"leather", hex(0x2A2830)}, {"collar", hex(0xB9A98C)}, {"cuffs", hex(0x26242B)}, {"scarf", hex(0x24262E)}, {"hair", hex(0x6E6B69)}, {"beard", hex(0x4A4644)}, {"trousers", hex(0x3D3C42)}, {"trouser_seams", hex(0x4C4B52)}, {"shoes", hex(0x2A2523)}};
constexpr Dye mangos[]{{"kev.skin", hex(0x5F4030)}, {"kev.lips", hex(0x5A3A33)}, {"kev.beard", hex(0x2A2422)}, {"shirt.shirt", hex(0x4A5238)}, {"shirt.collar", hex(0x424A32)}, {"harness.vest", hex(0xB0652A)}, {"harness.side", hex(0x8E4F22)}, {"harness.strap", hex(0x3A2A1C)}, {"harness.pads", hex(0x4A5238)},
                       {"legs.trousers", hex(0x4B4C3C)}, {"legs.seams", hex(0x5C5D4B)}, {"legs.shoes", hex(0x2B241E)}};
constexpr Dye fbi[]{{"jacket", hex(0x2B3342)}, {"trousers", hex(0x3C475A)}, {"trouser_seams", hex(0x2F3848)}, {"camouflage", hex(0x222936)}, {"vest", hex(0x1F2329)}, {"pouches", hex(0x272C33)}, {"webbing", hex(0x1B1E23)}, {"cap", hex(0x232A36)}, {"scarf", hex(0x2A3140)}, {"badge", hex(0xD8D9DC)}, {"shoes", hex(0x5B4A38)}, {"knee_pads", hex(0x1E2126)}};
constexpr Dye ava[]{{"sally.hair", hex(0x4A3022)}, {"sally.strands", hex(0x5A3B2A)}, {"shirt.shirt", hex(0xA9BBD4)}, {"shirt.collar", hex(0xB5C6DC)}, {"waistcoat.vest", hex(0x1F2A3E)}, {"waistcoat.satin", hex(0x182132)}, {"waistcoat.tie", hex(0x26324A)}, {"legs.trousers", hex(0x263044)}, {"legs.seams", hex(0x35415A)}};
constexpr Dye ricksaw[]{{"jacket", hex(0x33405A)}, {"leather", hex(0x26304A)}, {"collar", hex(0x1D2330)}, {"cuffs", hex(0x1D2330)}, {"scarf", hex(0x7E8794)}, {"trousers", hex(0x55585F)}, {"trouser_seams", hex(0x44474D)}, {"badge", hex(0xD6D9DE)}};
constexpr Dye delrow[]{{"jacket", hex(0x4A5058)}, {"trousers", hex(0x3A3F46)}, {"trouser_seams", hex(0x2F3339)}, {"camouflage", hex(0x33383F)}, {"vest", hex(0x24272C)}, {"pouches", hex(0x2D3137)}, {"webbing", hex(0x202328)}, {"cap", hex(0x2B2F35)}, {"scarf", hex(0x5C626B)}, {"badge", hex(0xE2C04A)}, {"shoes", hex(0x26282B)}};
constexpr Dye seal[]{{"jacket", hex(0xA08F6B)}, {"trousers", hex(0x8F8061)}, {"trouser_seams", hex(0x786B50)}, {"camouflage", hex(0x6E6248)}, {"vest", hex(0x7A6D4E)}, {"pouches", hex(0x857858)}, {"webbing", hex(0x5F553E)}, {"cap", hex(0x8C7E5E)}, {"scarf", hex(0x6C7A8A)}, {"shoes", hex(0x8A7350)}};
constexpr Dye squadron[]{{"jacket", hex(0x2A2C30)}, {"trousers", hex(0x26282C)}, {"trouser_seams", hex(0x1C1E21)}, {"camouflage", hex(0x222427)}, {"vest", hex(0x1A1B1E)}, {"pouches", hex(0x212326)}, {"webbing", hex(0x17181A)}, {"cap", hex(0x1F2124)}, {"scarf", hex(0x3B3E44)}, {"badge", hex(0x9AA0A8)}, {"shoes", hex(0x1B1C1E)}, {"knee_pads", hex(0x18191B)}};
constexpr Dye commando[]{{"jacket", hex(0x5B6A48)}, {"trousers", hex(0x4E5B3E)}, {"trouser_seams", hex(0x3F4A32)}, {"camouflage", hex(0x3A452F)}, {"vest", hex(0x2F3627)}, {"pouches", hex(0x3B4431)}, {"webbing", hex(0x262C20)}, {"cap", hex(0x465237)}, {"scarf", hex(0x7D8268)}, {"badge", hex(0xC9B24A)}};

constexpr Agent agents[]{
    {"Bloody Darryl The Strapped", Agent::T, Agent::Magenta, MODEL_AGENTS, "mask darryl harness legs hands", {}},
    {"Rezan the Redshirt", Agent::T, Agent::Magenta, MODEL_AGENTS, "rezan rezan_head hands", {}},
    {"Sir Bloody Miami Darryl", Agent::T, Agent::Red, MODEL_AGENTS, "mask shirt braces legs hands", miami},
    {"Safecracker Voltzmann", Agent::T, Agent::Magenta, MODEL_AGENTS, "volt slick specs shirt waistcoat legs hands", voltzmann},
    {"Little Kev", Agent::T, Agent::Purple, MODEL_AGENTS, "kev specs shirt waistcoat legs hands", kev},
    {"Getaway Sally", Agent::T, Agent::Purple, MODEL_AGENTS, "sally shirt waistcoat legs hands", getaway},
    {"Mint", Agent::Models, Agent::Red, MODEL_MINT, "", {}},
    {"Soldier", Agent::Models, Agent::Magenta, MODEL_SOLDIER, "", {}},
    {"Xbot", Agent::Models, Agent::Purple, MODEL_XBOT, "", xbot},
    {"Robot", Agent::Models, Agent::Blue, MODEL_ROBOT, "", {}},
    {"Michelle", Agent::Models, Agent::Magenta, MODEL_MICHELLE, "", {}},
    {"Miyu", Agent::Models, Agent::Purple, MODEL_MIYU, "", {}},
    {"FBI", Agent::Models, Agent::Red, MODEL_SOLDIER, "", fbi},
    {"Special Agent Ava", Agent::CT, Agent::Red, MODEL_AGENTS, "sally shirt waistcoat legs hands", ava},
    {"Lt. Commander Ricksaw", Agent::CT, Agent::Magenta, MODEL_OPERATOR, "", ricksaw},
    {"Markus Delrow", Agent::CT, Agent::Purple, MODEL_SOLDIER, "", delrow},
    {"Seal Team 6 Soldier", Agent::CT, Agent::Blue, MODEL_SOLDIER, "", seal},
    {"B Squadron Officer", Agent::CT, Agent::Blue, MODEL_SOLDIER, "", squadron},
    {"3rd Commando Company", Agent::CT, Agent::Blue, MODEL_SOLDIER, "", commando},
    {"'Medium Rare' Crasswater", Agent::Elsewhere, Agent::Red, MODEL_AGENTS, "volt slick band tank fatigues hands", crasswater},
    {"'The Doctor' Romanov", Agent::Elsewhere, Agent::Red, MODEL_AGENTS, "kev specs crest rezan hands", romanov},
    {"Arno The Overgrown", Agent::Elsewhere, Agent::Magenta, MODEL_AGENTS, "volt cloth tank fatigues hands", arno},
    {"Blackwolf", Agent::Elsewhere, Agent::Magenta, MODEL_OPERATOR, "", blackwolf},
    {"Col. Mangos Dabisi", Agent::Elsewhere, Agent::Purple, MODEL_AGENTS, "kev specs beret shirt harness legs hands", mangos},
};

// ---------------------------------------------------------------- which part is what
struct Surface { std::string_view part; Stuff kind; float more = 0; };
constexpr Surface surfaces[]{                   // by the whole name or by its last word; more: stubble, folds, the left glove in the shadow of the rifle
    {"rezan.jacket", kLeather}, {"rezan.patch", kLeather}, {"rezan.trousers", kLeather}, {"rezan.collar", kFur}, {"rezan_head.skin", kSkin, .55f}, {"rezan.scarf", kCloth, .006f}, {"volt.skin", kSkin, .55f}, {"tank.tags", kPlain},
    {"darryl.shirt", kOrnament}, {"harness.vest", kLeather}, {"harness.side", kLeather}, {"mask.shell", kShell}, {"mask.dark", kShell, 1},
    {"skin", kSkin}, {"hair", kHair}, {"strands", kHair}, {"beard", kHair}, {"sweater", kKnit}, {"knit", kKnit}, {"scarf", kCloth},
    {"leather", kLeather}, {"shoes", kLeather}, {"strap", kLeather}, {"dark", kLeather}, {"pads", kLeather}, {"edge", kLeather}, {"gloves", kLeather, 1}, {"belt", kLeather},
    {"jacket", kCloth}, {"trousers", kCloth}, {"shirt", kCloth}, {"collar", kCloth}, {"band", kCloth}, {"bag", kCloth}, {"holster", kCloth}, {"vest", kCloth}, {"satin", kCloth}, {"tie", kCloth},
    {"turned", kCloth}, {"lining", kCloth}, {"cuffs", kCloth}, {"cap", kCloth}, {"webbing", kCloth}, {"pouches", kCloth}, {"camouflage", kCloth}, {"sleeves", kCloth}, {"cloth", kCloth}, {"socks", kCloth}};
Surface SurfaceOf(std::string_view part) {
    for (const auto& s : surfaces) if (part == s.part) return s;
    const std::string_view last = part.substr(part.rfind('.') + 1);
    for (const auto& s : surfaces) if (last == s.part) return s;
    return {part, kPlain};
}
bool Wears(std::string_view groups, std::string_view part) {
    const std::string_view group = part.substr(0, part.find('.'));
    while (!groups.empty()) {
        const size_t end = std::min(groups.find(' '), groups.size());
        if (groups.substr(0, end) == group) return true;
        groups.remove_prefix(std::min(groups.size(), end + 1));
    }
    return false;
}

// ---------------------------------------------------------------- the picture
// The camera and the place of the figure that put its joints where the reference shows them; both were fitted together with the stance
//. It turns about the middle of the card.
constexpr float distance_ = 5, eyeHeight = .93f, lookHeight = .863f, perMetre = 231.3f, turned = .0785f;
constexpr Vec3 stands{.0524f, 0, .0333f};
// The joints that are drawn do not lie exactly on the bones: how far off, in the frame of the bone (metres)
struct Anchor { const char* bone; Vec3 off; };
constexpr Anchor anchors[Figure::jointCount]{
    {"head", {.023f, .110f, -.017f}}, {"neck", {-.008f, .042f, -.015f}}, {"chest", {-.006f, .137f, .007f}}, {"spine", {.002f, .144f, .012f}}, {"spine", {.009f, .033f, .006f}}, {"hips", {-.001f, .029f, .003f}},
    {"arm.R", {.004f, .008f, -.008f}}, {"forearm.R", {.001f, 0, -.002f}}, {"hand.R", {.012f, .006f, -.012f}}, {"arm.L", {-.012f, .006f, -.005f}}, {"forearm.L", {-.003f, .006f, -.010f}}, {"hand.L", {-.024f, .017f, .014f}},
    {"thigh.R", {-.008f, .029f, -.001f}}, {"shin.R", {.007f, .036f, .005f}}, {"foot.R", {-.002f, -.006f, .008f}}, {"thigh.L", {.004f, .027f, -.019f}}, {"shin.L", {.005f, .046f, -.011f}}, {"foot.L", {.003f, -.005f, .004f}}};

// The outermost points at every bone, read from the file: the scene keeps the points only on the graphics card
struct Head { char name[32]; float look[8]; uint32_t points, corners; };
std::vector<Vertex> HullOf(std::span<const std::byte> file, const std::vector<int>& parts) {
    constexpr size_t boneSize = 100;
    uint32_t count[2];
    std::memcpy(count, file.data() + 4, sizeof count);
    std::vector<Head> heads(count[0]);
    std::memcpy(heads.data(), file.data() + 12, heads.size() * sizeof(Head));
    size_t at = 12 + heads.size() * sizeof(Head) + count[1] * boneSize;
    std::vector<Vec3> ways;
    for (int i = 0; i < 27; i++) if (i != 13) ways.push_back(unit({float(i % 3 - 1), float(i / 3 % 3 - 1), float(i / 9 - 1)}));
    struct Best { float reach = -1e9f; Vertex v; };
    std::vector<Best> best(count[1] * ways.size());
    std::vector<Vertex> points;
    for (size_t p = 0; p < heads.size(); p++) {
        points.resize(heads[p].points);
        std::memcpy(points.data(), file.data() + at, points.size() * sizeof(Vertex));
        at += points.size() * sizeof(Vertex) + heads[p].corners * sizeof(uint32_t);
        if (std::ranges::find(parts, int(p)) == parts.end()) continue;
        for (const Vertex& v : points) {
            const size_t bone = v.bone[size_t(std::ranges::max_element(v.weight) - v.weight.begin())];
            for (size_t k = 0; k < ways.size() && bone < count[1]; k++)
                if (Best& b = best[bone * ways.size() + k]; dot(v.p, ways[k]) > b.reach) b = {dot(v.p, ways[k]), v};
        }
    }
    std::vector<Vertex> hull;
    for (const Best& b : best) if (b.reach > -1e9f) hull.push_back(b.v);
    return hull;
}
Vec3 Moved(const Vertex& v, const Pose& pose) {
    Vec3 p;
    for (size_t k = 0; k < 4; k++) if (v.weight[k]) p = p + pose.skin[v.bone[k]].Point(v.p) * (float(v.weight[k]) / 255);
    return p;
}
Light Daylight() {
    Light l;
    l.key = {-.55f, .70f, .9f}, l.power = 1.2f, l.rim = {.9f, .5f, -.7f}, l.rimPower = .28f, l.sky = rgb(166, 169, 176);
    return l;
}
} // namespace

std::span<const Agent> Agents() { return agents; }
int AgentNamed(std::string_view name) {
    const auto it = std::ranges::find(agents, name, &Agent::name);
    return it == std::end(agents) ? -1 : int(it - std::begin(agents));
}

bool Figure::Start(Gpu& g) {
    gpu = &g, outfits.resize(std::size(agents));
    return scene.Create(g) && (surface = scene.AddMaterial("figure", ResourceText(SHADER_FIGURE))) >= 0 && scene.Load(rifle, Resource(MODEL_DRAGON)) && Load(stance, Resource(MOTION_STANCE)) && Load(idle, Resource(MOTION_IDLE));
}
const Figure::Outfit* Figure::Dress(int agent) {
    if (agent < 0 || agent >= int(outfits.size())) return nullptr;
    Outfit& o = outfits[size_t(agent)];
    if (o.from) return &o;
    const Agent& a = agents[agent];
    auto it = std::ranges::find(wardrobes, a.model, &Wardrobe::id);
    if (it == wardrobes.end()) {
        it = wardrobes.emplace(wardrobes.end());
        if (!scene.Load(it->model, Resource(a.model))) { wardrobes.erase(it); return nullptr; }
        it->id = a.model;
    }
    std::vector<int> parts;
    for (int i = 0; i < int(it->model.parts.size()); i++) {
        const Model::Part& p = it->model.parts[size_t(i)];
        if (!a.wears.empty() && !Wears(a.wears, p.name)) continue;
        const auto dye = std::ranges::find(a.dyes, std::string_view(p.name), &Dye::part);
        const bool dyed = dye != a.dyes.end();
        const Surface s = SurfaceOf(p.name);
        const int kind = dyed && dye->kind ? dye->kind : s.kind;
        o.layers.push_back({i, float(kind), kind ? s.more : p.look[5], dyed ? Color::From(dye->color) : Color{p.look[0], p.look[1], p.look[2], 1}});
        if (!std::string_view(p.name).ends_with(".jacket")) parts.push_back(i);     // the box lies on the body, not on thick clothes
    }
    o.hull = HullOf(Resource(a.model), parts), o.from = &*it;
    return &o;
}
void Figure::Body(const Outfit& o, const Pose& pose, const Matrix& place, const Light& light, const Paint& paint) {
    for (const Layer& l : o.layers) {
        const Model::Part& part = o.from->model.parts[size_t(l.part)];
        const bool hand = part.name.starts_with("glove") || part.name.starts_with("hands.");
        const ImU32 one = hand && paint.hands ? paint.hands : paint.body;
        Material m;
        m.shader = surface;
        if (!one || paint.cover < 1) {
            m.Set(0, l.color.r, l.color.g, l.color.b, part.look[3]).Set(1, part.look[4], l.kind, 0, l.more);
            scene.Draw(part.mesh, light.On(m), place, pose.skin);
        }
        if (one) {
            const Color c = Color::From(one);
            m.Set(0, c.r, c.g, c.b, paint.cover).Set(1, 0, float(paint.material), 1), m.mode = paint.cover < 1 ? Material::Over : Material::Solid;
            scene.Draw(part.mesh, light.On(m), place, pose.skin);
        }
    }
}

void Figure::Draw(UINT pixelsW, UINT pixelsH, int agent, float yaw, float seconds, const Paint& paint) {
    const Outfit* o = Dress(agent);
    const Matrix place = Matrix::Turn({0, 1, 0}, turned) * Matrix::Move(stands) * Matrix::Turn({0, 1, 0}, yaw);
    const Camera camera{{0, eyeHeight, distance_}, {0, lookHeight, 0}, 2 * std::atan(h / 2 / (perMetre * distance_)), .5f, 20};
    if (!scene.Begin(pixelsW, pixelsH, camera, seconds, {0, 0, 0, 0})) return;
    if (o) {
        const Model& body = o->from->model;
        const Pose pose = body.Posed(stance.At(seconds));
        const auto seen = [&](Vec3 v) { const Vec3 q = camera.Project(place.Point(v), w, h); return ImVec2(q.x, q.y); };
        for (int i = 0; i < jointCount; i++) joint[i] = seen(pose.bones[size_t(body.Find(anchors[i].bone))].Point(anchors[i].off));
        Vec3 low{9, 9, 9}, high{-9, -9, -9};
        ImVec2 a{9999, 9999}, b{-9999, -9999};
        for (const Vertex& v : o->hull) {
            const Vec3 p = Moved(v, pose);
            const ImVec2 q = seen(p);
            low = {std::min(low.x, p.x), std::min(low.y, p.y), std::min(low.z, p.z)}, high = {std::max(high.x, p.x), std::max(high.y, p.y), std::max(high.z, p.z)};
            a = {std::min(a.x, q.x), std::min(a.y, q.y)}, b = {std::max(b.x, q.x), std::max(b.y, q.y)};
        }
        box = {a.x, a.y, b.x - a.x, b.y - a.y};
        for (int i = 0; i < 8; i++) corner[i] = seen({i & 1 ? high.x : low.x, i & 2 ? high.y : low.y, i & 4 ? high.z : low.z});

        const Light light = Daylight();
        Body(*o, pose, place, light, paint);
        const Matrix held = pose.skin[size_t(body.Find("weapon"))] * place;
        for (size_t i = 0; i < rifle.parts.size(); i++) {
            const Model::Part& part = rifle.parts[i];
            const Color c = Color::From(paint.gun);
            Material m;
            m.shader = surface;
            if (paint.gun) m.Set(0, c.r, c.g, c.b, 1).Set(1, 0, float(paint.material), 1);
            else {
                constexpr std::string_view painted[]{"paint", "paint2", "metal", "dark"};
                const auto it = std::ranges::find(painted, part.name);
                m.Set(0, part.look[0], part.look[1], part.look[2], part.look[3]);
                m.Set(1, part.look[4], float(it == std::end(painted) ? kPlain : kRifle), 0, it == std::end(painted) ? 0.f : float(it - std::begin(painted) + 1));
            }
            scene.Draw(part.mesh, light.On(m), held);
        }
    }
    scene.End();
}

ImTextureID Figure::Portrait(int agent, UINT pixelsW, UINT pixelsH) {
    if (!Dress(agent)) return 0;
    Outfit& o = outfits[size_t(agent)];
    if (!o.portrait.picture || o.portrait.w != pixelsW || o.portrait.h != pixelsH) {
        const Camera camera{{-.55f, 1.62f, 3}, {.01f, 1.50f, 0}, .235f, .5f, 20};
        if (!scene.Begin(pixelsW, pixelsH, camera, 0, {0, 0, 0, 0})) return 0;
        Body(o, o.from->model.Posed(idle.At(0)), {}, Daylight(), {});
        scene.End();
        if (!scene.Copy(o.portrait)) return 0;
    }
    return reinterpret_cast<ImTextureID>(o.portrait.picture.Get());
}
} // namespace fluensia
