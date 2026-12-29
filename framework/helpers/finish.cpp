#include "../headers/finish.hpp"
#include "../headers/host.hpp"
#include "../data/skins_ids.h"
#include <random>

namespace fluensia {
namespace {
struct File { const char* name; int id; };
constexpr File files[]{
    {"ak", MODEL_SKIN_AK}, {"awm", MODEL_SKIN_AWM}, {"deagle", MODEL_SKIN_DEAGLE}, {"galil", MODEL_SKIN_GALIL}, {"glock", MODEL_SKIN_GLOCK}, {"m4", MODEL_SKIN_M4},
    {"m4long", MODEL_SKIN_M4LONG}, {"m60", MODEL_SKIN_M60}, {"mp9", MODEL_SKIN_MP9}, {"ssg", MODEL_SKIN_SSG}, {"ump45", MODEL_SKIN_UMP45}, {"usp", MODEL_SKIN_USP},
    {"bayonet", MODEL_SKIN_BAYONET}, {"butterfly", MODEL_SKIN_BUTTERFLY}, {"falchion", MODEL_SKIN_FALCHION}, {"flip", MODEL_SKIN_FLIP}, {"karambit", MODEL_SKIN_KARAMBIT},
    {"bowie", MODEL_SKIN_BOWIE}, {"classic", MODEL_SKIN_CLASSIC}, {"gut", MODEL_SKIN_GUT}, {"huntsman", MODEL_SKIN_HUNTSMAN}, {"kukri", MODEL_SKIN_KUKRI},
    {"m9", MODEL_SKIN_M9}, {"navaja", MODEL_SKIN_NAVAJA}, {"p250", MODEL_SKIN_P250}, {"p2000", MODEL_SKIN_P2000}, {"fiveseven", MODEL_SKIN_FIVESEVEN},
    {"duals", MODEL_SKIN_DUALS}, {"cz75", MODEL_SKIN_CZ75}, {"tec9", MODEL_SKIN_TEC9}, {"r8", MODEL_SKIN_R8}, {"zeus", MODEL_SKIN_ZEUS},
    {"mac10", MODEL_SKIN_MAC10}, {"mp7", MODEL_SKIN_MP7}, {"mp5", MODEL_SKIN_MP5}, {"p90", MODEL_SKIN_P90}, {"bizon", MODEL_SKIN_BIZON},
    {"sg553", MODEL_SKIN_SG553}, {"famas", MODEL_SKIN_FAMAS}, {"aug", MODEL_SKIN_AUG}, {"g3sg1", MODEL_SKIN_G3SG1}, {"scar20", MODEL_SKIN_SCAR20},
    {"nova", MODEL_SKIN_NOVA}, {"xm1014", MODEL_SKIN_XM1014}, {"sawedoff", MODEL_SKIN_SAWEDOFF}, {"mag7", MODEL_SKIN_MAG7},
    {"charm 0", MODEL_CHARM_KEY}, {"charm 1", MODEL_CHARM_ROBOT}, {"charm 2", MODEL_CHARM_CRYSTAL}, {"charm 3", MODEL_CHARM_LANTERN}, {"chain", MODEL_CHARM_CHAIN},
};

// The noise of the patterns: a square of 512 that repeats
constexpr int side = 512;
ImTextureID noise = 0;
float Smooth(float t) { return t * t * (3 - 2 * t); }
struct Dice {
    std::vector<float> value;
    explicit Dice(unsigned seed) : value(65536) {
        std::mt19937 random(seed);
        for (auto& v : value) v = float(random() >> 8) / 16777216.f;
    }
    float At(int x, int y) const { return value[size_t((y & 255) * 256 + (x & 255))]; }
};
// clouds of five sizes; `first` cells in the largest one, all of them repeat after the picture
void Clouds(const Dice& d, int first, std::vector<float>& out) {
    out.assign(size_t(side) * side, 0);
    float sum = 0, a = .5f;
    for (int cells = first, k = 0; k < 5; cells *= 2, a *= .5f, k++) {
        sum += a;
        for (int y = 0; y < side; y++) {
            const float v = float(y) * float(cells) / side, fy = Smooth(v - std::floor(v));
            const int j = int(v), j1 = (j + 1) % cells;
            for (int x = 0; x < side; x++) {
                const float u = float(x) * float(cells) / side, fx = Smooth(u - std::floor(u));
                const int i = int(u), i1 = (i + 1) % cells, o = k * 57;
                out[size_t(y) * side + size_t(x)] += a * lerp(lerp(d.At(i + o, j), d.At(i1 + o, j), fx), lerp(d.At(i + o, j1), d.At(i1 + o, j1), fx), fy);
            }
        }
    }
    // spread to the whole range: the middle at .5
    for (auto& v : out) v = std::clamp((v / sum - .5f) * 1.55f + .5f, 0.f, 1.f);
}
const std::vector<uint32_t>& NoisePixels() {
    static const std::vector<uint32_t> pixels = [] {
        std::vector<float> a, b;
        Clouds(Dice(11), 4, a), Clouds(Dice(23), 5, b);
        const Dice places(37);
        constexpr int cells = 12;
        std::vector<uint32_t> out(size_t(side) * side);
        const auto byte = [](float v) { return uint32_t(std::clamp(v, 0.f, 1.f) * 255 + .5f); };
        for (int y = 0; y < side; y++)
            for (int x = 0; x < side; x++) {
                const float u = float(x) * cells / side, v = float(y) * cells / side;
                const int i = int(u), j = int(v);
                float first = 9, second = 9;
                for (int n = 0; n < 9; n++) {
                    const int cx = i + n % 3 - 1, cy = j + n / 3 - 1, wx = (cx + cells) % cells, wy = (cy + cells) % cells;
                    const float dx = float(cx) + places.At(wx, wy) - u, dy = float(cy) + places.At(wx + 100, wy) - v, l = std::sqrt(dx * dx + dy * dy);
                    if (l < first) second = first, first = l;
                    else second = std::min(second, l);
                }
                const size_t at = size_t(y) * side + size_t(x);
                out[at] = byte(a[at]) | byte(b[at]) << 8 | byte(first) << 16 | byte(second - first) << 24;
            }
        return out;
    }();
    return pixels;
}
bool NoiseReady(Gpu& gpu) { return noise || (noise = gpu.Create(side, side, NoisePixels().data(), true)) != 0; }

// The outermost points of a model in all directions, from the vertices of its file (the format is described at Scene::Load)
std::vector<Vec3> HullOf(std::span<const std::byte> file) {
    constexpr int around = 24, up = 11;
    std::vector<Vec3> ways, out;
    for (int j = 0; j < up; j++)
        for (int i = 0; i < around; i++) {
            const float a = 2 * pi * (float(i) + .5f * float(j & 1)) / around, b = pi * (float(j) + .5f) / up - pi / 2;
            ways.push_back({std::cos(b) * std::cos(a), std::sin(b), std::cos(b) * std::sin(a)});
        }
    out.resize(ways.size());
    std::vector<float> far_(ways.size(), -1e9f);
    const auto number = [&](size_t at) { uint32_t v = 0; std::memcpy(&v, file.data() + at, 4); return v; };
    const uint32_t parts = number(4), bones = number(8);
    size_t at = 12 + size_t(parts) * 72 + size_t(bones) * 100;
    for (uint32_t p = 0; p < parts; p++) {
        const uint32_t points = number(12 + size_t(p) * 72 + 64), order = number(12 + size_t(p) * 72 + 68);
        for (uint32_t i = 0; i < points; i++, at += sizeof(Vertex)) {
            Vec3 v;
            std::memcpy(&v, file.data() + at, sizeof v);
            for (size_t k = 0; k < ways.size(); k++)
                if (const float d = dot(v, ways[k]); d > far_[k]) far_[k] = d, out[k] = v;
        }
        at += size_t(order) * 4;
    }
    return out;
}

// how a part takes the skin
enum class Take { Pattern, Color, Own };
struct Taken { Take how = Take::Own; unsigned color = 0; };
Taken HowOf(const Finish& f, std::string_view part, bool knife) {
    const bool main = part == "paint", second = part == "paint2" || (knife && (part == "dark" || part == "wrap"));
    if (main || second) {
        if (main != f.turned || !f.grip) return {Take::Pattern};
        return f.grip == 1 ? Taken{} : Taken{Take::Color, f.grip};
    }
    if (part == "edge") return {f.metal >= .75f && f.pattern != Pattern::Plain ? Take::Pattern : Take::Own};      // paint is ground off there
    if (part == "dark" && f.rubber) return f.rubber == 1 ? Taken{Take::Pattern} : Taken{Take::Color, f.rubber};
    if (part == "metal" && f.steel) return f.steel == 1 ? Taken{Take::Pattern} : Taken{Take::Color, f.steel};
    return {};
}
// The knives of the reference come in other colours than the shared models: colour, roughness, metal of a part without a skin
struct Bare { std::string_view model, part; float look[5]; };
constexpr Bare bare[]{
    {"falchion", "paint", {.78f, .79f, .79f, .32f, .4f}}, {"falchion", "dark", {.12f, .12f, .125f, .5f, 0}},
    {"karambit", "paint", {.88f, .88f, .87f, .26f, .4f}}, {"karambit", "dark", {.25f, .255f, .255f, .6f, 0}},
    {"butterfly", "paint", {.52f, .54f, .54f, .34f, .45f}}, {"butterfly", "dark", {.47f, .45f, .38f, .5f, 0}}, {"butterfly", "metal", {.14f, .142f, .148f, .42f, .4f}}};
Material Make(int shader, const Finish* f, const Dress* d, const Model::Part& part, const Model& model, std::string_view name, bool knife, const Lamps& lamps) {
    Material m;
    const auto other = std::ranges::find_if(bare, [&](const Bare& b) { return b.model == name && b.part == part.name; });
    const float* own = other == std::end(bare) ? nullptr : other->look;
    m.shader = shader, m.texture[0] = noise;
    const Taken t = f ? HowOf(*f, part.name, knife) : Taken{};
    const auto rgb = [&](int row, unsigned c, float more) {
        m.Set(row, float(c >> 16 & 255) / 255, float(c >> 8 & 255) / 255, float(c & 255) / 255, more);
    };
    const float wear = d ? d->wear : 0, seed = d ? float(d->seed) : 1;
    const float more[4]{t.how == Take::Pattern ? float(f->pattern) : 0, f ? f->scale : 1, seed, wear};
    if (!own) own = part.look.data();
    float rough = own[3], metal = own[4];
    if (t.how == Take::Own) {
        m.Set(0, own[0], own[1], own[2], 0), m.Set(1, own[0] * .78f, own[1] * .78f, own[2] * .78f, 1), m.Set(2, 0, 0, 0, 1), m.Set(3, 0, 0, 0, wear);
    } else {
        for (int i = 0; i < 4; i++) {
            unsigned c = t.how == Take::Pattern ? f->color[size_t(i)] : i < 2 ? t.color : 0;
            if (t.how == Take::Pattern && d && d->painted & 1u << i) c = Color::From(d->paint[size_t(i)].First()).Rgb24();
            rgb(i, c, more[i]);
        }
        rough = f->rough, metal = f->metal;
        if (t.how == Take::Color) rough = std::max(rough, .4f), metal = std::min(metal, .3f);
    }
    m.Set(4, rough, metal, model.high.x - model.low.x, lamps.around);
    m.Set(5, lamps.key.x, lamps.key.y, lamps.key.z, lamps.power);
    m.Set(6, lamps.back.x, lamps.back.y, lamps.back.z, lamps.backPower);
    const std::string_view its = part.name;
    m.Set(7, t.how == Take::Own ? .5f : 1.f, its == "paint" ? 0.f : its == "metal" ? 2.f : its == "dark" ? 3.f : 1.f, part.look[5], 1);
    return m;
}
// only: the pattern that is needed, -1 for all of them
int Add(Scene& scene, int only) {
    const std::string head = only < 0 ? std::string() : "#define ONLY " + std::to_string(only) + "\n";
    return scene.AddMaterial("skins finish", head + std::string(ResourceText(SHADER_SKIN_FINISH)));
}
struct Named { const Finish* finish = nullptr; bool knife = false; };
Named ByName(std::string_view skin) {
    static const Collection all;
    const size_t cut = skin.find(" | ");
    const int w = all.Find(skin.substr(0, cut)), s = w < 0 || cut == std::string_view::npos ? -1 : all.FindSkin(w, skin.substr(cut + 3));
    if (s < 0) return {};
    const Weapon& weapon = all.weapons[size_t(w)];
    return {&weapon.skins[size_t(s)].finish, weapon.kind == Kind::Knife};
}
} // namespace

int AddFinish(Gpu& gpu, Scene& scene, std::string_view skin) {
    const Finish* f = ByName(skin).finish;
    return NoiseReady(gpu) ? Add(scene, f ? int(f->pattern) : 0) : -1;
}
Material Coated(int shader, std::string_view skin, const Model::Part& part, const Lamps& lamps) {
    static const Model empty;
    const Named n = ByName(skin);
    return Make(shader, n.finish, nullptr, part, empty, {}, n.knife, lamps);
}

void Armory::Start(Gpu& g, std::initializer_list<Scene*> all) {
    gpu = &g, scenes = all, shaders.assign(scenes.size(), -1);
    work = std::async(std::launch::async, [this] {
        NoisePixels();
        for (size_t i = 0; i < scenes.size(); i++)
            if ((shaders[i] = Add(*scenes[i], -1)) < 0) return false;
        return true;
    });
}
bool Armory::Ready(bool wait) {
    if (work.valid() && (wait || work.wait_for(std::chrono::seconds(0)) == std::future_status::ready)) ready = work.get() && NoiseReady(*gpu);
    return ready;
}
ImTextureID Armory::Noise() const { return noise; }
int Armory::Shader(const Scene& scene) const {
    const auto it = std::ranges::find(scenes, &scene);
    return it == scenes.end() ? -1 : shaders[size_t(it - scenes.begin())];
}
const Armory::Thing* Armory::Get(std::string_view name) {
    if (const auto it = things.find(name); it != things.end()) return it->second.get();
    auto& t = things[std::string(name)];
    for (const auto& f : files) {
        if (name != f.name) continue;
        auto read = std::make_unique<Thing>();
        if (!scenes.empty() && scenes[0]->Load(read->model, Resource(f.id))) read->hull = HullOf(Resource(f.id)), t = std::move(read);
    }
    return t.get();
}
void Armory::Draw(Scene& scene, const Weapon& weapon, const Skin* skin, const Dress* dress, const Matrix& place, const Lamps& lamps, const Pose* pose) {
    const Thing* thing = Get(weapon.model);
    if (!thing) return;
    const Finish* finish = !skin || skin->finish.bare ? nullptr : dress && skin->held ? &*skin->held : &skin->finish;       // only what is held has a dress
    for (const auto& part : thing->model.parts) {
        const Material m = Make(Shader(scene), finish, dress, part, thing->model, weapon.model, weapon.kind == Kind::Knife, lamps);
        scene.Draw(part.mesh, m, place, pose ? std::span<const Matrix>(pose->skin) : std::span<const Matrix>());
    }
}
void Armory::Draw(Scene& scene, const Model& model, const Matrix& place, const Lamps& lamps, const Pose* pose) {
    for (const auto& part : model.parts)
        scene.Draw(part.mesh, Make(Shader(scene), nullptr, nullptr, part, model, {}, false, lamps), place, pose ? std::span<const Matrix>(pose->skin) : std::span<const Matrix>());
}
} // namespace fluensia
