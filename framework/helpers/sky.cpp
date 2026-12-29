#include "../headers/sky.hpp"
#include "../headers/clouds.hpp"
#include "../data/sky_ids.h"

namespace fluensia {
namespace {
constexpr double beat = .2;                 // the picture of the clouds is made anew five times a second
constexpr int tileW = 24, tileH = 16, atlas = 512, perRow = atlas / tileW, tileCount = perRow * (atlas / tileH);
constexpr float menuBlur = 62, launcherBlur = 60;            // behind the panes, units
constexpr ImU32 veil = hex(0x131313), blackGround = hex(0x121212), blankScreen = hex(0x1D1D1D);
constexpr float veilShare = .325f;

struct Scene {
    Field field;
    ImTextureID tones = 0, covers = 0;
    float w = 0, h = 0, size = 0;
    int64_t tick = -1;
    int used = 0;                           // frame
    std::vector<ImVec4> share;              // of every cell: how much of it the sheets cover
    std::vector<ImVec4> colors;             // mean colour of every cell, for the panes
    uint64_t made = 0;                      // look of these colours
};
struct Tile { uint64_t key = 0; int used = -1; std::array<ImU32, size_t(tileW) * tileH> colors{}; };
struct State {
    Gpu* gpu = nullptr;
    Scene scenes[4];
    double seconds = 0;
    bool outside = false, fresh = true;
    bool blank = false;                     // the recording is plain while the window of the menu is made anew
    uint64_t version = 1;                   // counts the changes of the colours
    Palette seen;
    bool seenBlack = false;
    ImTextureID tiles = 0;
    Tile tile[tileCount];
    int next = 0;
    // the last Sky
    const Scene* scene = nullptr;
    ImVec2 origin{};
    float scale = 1;                        // pixels per unit
    bool menu = true;
} sky;

ImVec4 Vec(ImU32 c) { return ImGui::ColorConvertU32ToFloat4(c); }
ImVec4 operator*(ImVec4 a, float k) { return {a.x * k, a.y * k, a.z * k, a.w * k}; }
ImVec4 mixed(ImVec4 a, ImVec4 b, float t) { return {lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.z, b.z, t), 1}; }

Scene& Find(float w, float h, float size, bool launcher) {
    auto& gpu = *sky.gpu;
    Scene* s = nullptr;
    for (auto& q : sky.scenes) if (q.w == w && q.h == h && q.size == size) s = &q;
    if (!s) {
        s = std::min_element(std::begin(sky.scenes), std::end(sky.scenes), [](const Scene& a, const Scene& b) { return a.used < b.used; });
        s->w = w, s->h = h, s->size = size, s->tick = -1;
    }
    s->used = ImGui::GetFrameCount() + 1;
    const double shift = launcher ? beat / 2 : 0;           // the clouds of the launcher step in between those of the menu
    const auto tick = int64_t(std::floor((sky.seconds + shift) / beat + 1e-6));
    if (tick == s->tick) return *s;
    s->tick = tick, s->made = 0;
    Field& f = s->field;
    f.Paint(w, h, size, double(tick) * beat - shift, launcher ? launcherSheets : menuSheets);
    if (!s->tones) {
        const std::vector<uint8_t> empty(size_t(Field::mostFineX) * Field::mostFineY * 4);
        s->tones = gpu.Create(Field::mostX, Field::mostY, empty.data()), s->covers = gpu.Create(Field::mostFineX, Field::mostFineY, empty.data());
    }
    gpu.Update(s->tones, 0, 0, f.x, f.y, f.tones.data()), gpu.Update(s->covers, 0, 0, f.fineX, f.fineY, f.covers.data());
    s->share.assign(size_t(f.x) * size_t(f.y), {});
    for (int j = 0; j < f.fineY; j++) {
        const int y = std::min(f.y - 1, int((float(j) + .5f) * f.fine / f.cell));
        for (int i = 0; i < f.fineX; i++) {
            const uint8_t* c = &f.covers[(size_t(j) * size_t(f.fineX) + size_t(i)) * 4];
            ImVec4& to = s->share[size_t(y) * size_t(f.x) + size_t(std::min(f.x - 1, int((float(i) + .5f) * f.fine / f.cell)))];
            to.x += float(c[0] != 0), to.y += float(c[1] != 0), to.z += float(c[2] != 0), to.w += 1;
        }
    }
    return *s;
}
// the colours of the cells for this look
void Colour(Scene& s, bool menu) {
    const uint64_t made = sky.version * 2 + menu;
    if (s.made == made) return;
    s.made = made;
    const Field& f = s.field;
    const Palette& p = look.now;
    const ImVec4 top = Vec(p.sky[0]), middle = Vec(p.sky[1]), bottom = Vec(p.sky[2]), glow = Vec(p.glow), light = Vec(p.light), body = Vec(p.body), shade = Vec(p.shade), deep = Vec(p.deep), thin = Vec(p.thin);
    const auto bright = [&](float v) { return v < 0 ? mixed(light, glow, v * v) : v < 1 ? mixed(light, body, v * v) : mixed(body, shade, (v - 1) * (v - 1)); };
    s.colors.resize(s.share.size());
    for (int y = 0; y < f.y; y++) {
        const float down = unit(((float(y) + .5f) * f.cell / s.h - .1f) / .8f);
        const ImVec4 row = down < .5f ? mixed(top, middle, down * 2) : mixed(middle, bottom, down * 2 - 1);
        for (int x = 0; x < f.x; x++) {
            const size_t at = size_t(y) * size_t(f.x) + size_t(x);
            const uint8_t* code = &f.tones[at * 4];
            const ImVec4 part = s.share[at] * (1 / std::max(1.f, s.share[at].w));
            ImVec4 c = row;
            if (menu && look.black) c = Vec(blackGround);
            else {
                if (code[3]) { const float v = Field::Tone(code[3]); c = mixed(c, thin, v * v); }
                if (part.x > 0) c = mixed(c, bright(Field::Tone(code[0])), part.x);
                if (part.y > 0) { const float v = Field::Tone(code[1]); c = mixed(c, v < 1 ? mixed(shade, deep, .64f * v * v) : mixed(row, deep, .774f * (2 - v) * (2 - v)), part.y); }
                if (part.z > 0) c = mixed(c, bright(Field::Tone(code[2])), part.z);
                if (menu) c = mixed(c, Vec(veil), veilShare);
            }
            s.colors[at] = c;
        }
    }
}
// Blurs n values with a Gaussian that is mirrored at both ends of a length and gives the result at m even places from one
// end to the other: row j of the matrix holds the weights of the place j
void Weights(std::vector<float>& to, int m, int n, float length, float spread) {
    to.assign(size_t(m) * size_t(n), 1.f / float(n));
    for (int k = 1; k < n; k++) {
        const float q = spread * pi * float(k) / length, a = 2 * std::exp(-q * q / 2) / float(n);
        if (a < 1e-4f / float(n)) break;
        for (int i = 0; i < n; i++) {
            const float c = a * std::cos(pi * float(k) * (float(i) + .5f) / float(n));
            for (int j = 0; j < m; j++) to[size_t(j) * size_t(n) + size_t(i)] += c * std::cos(pi * float(k) * float(j) / float(m - 1));
        }
    }
}
Behind Place(int index) {
    const float x = float(index % perRow * tileW), y = float(index / perRow * tileH);
    return {sky.tiles, {(x + .5f) / atlas, (y + .5f) / atlas}, {(x + tileW - .5f) / atlas, (y + tileH - .5f) / atlas}, index};
}
int Free(uint64_t key) {                    // the tile that was not used for the longest time
    const int now = ImGui::GetFrameCount();
    for (int k = 0; k < tileCount; k++) {
        const int i = (sky.next + k) % tileCount;
        if (sky.tile[i].used >= now - 1) continue;
        sky.tile[i] = {key, now}, sky.next = (i + 1) % tileCount;
        return i;
    }
    return 0;
}
int Known(uint64_t key) {
    for (int i = 0; i < tileCount; i++) if (sky.tile[i].key == key) return sky.tile[i].used = ImGui::GetFrameCount(), i;
    return -1;
}
Behind Upload(uint64_t key, const std::vector<ImVec4>& c) {
    const int index = Free(key);
    auto& out = sky.tile[index].colors;
    for (size_t i = 0; i < out.size(); i++) out[i] = ImGui::ColorConvertFloat4ToU32({c[i].x, c[i].y, c[i].z, 1});
    sky.gpu->Update(sky.tiles, index % perRow * tileW, index / perRow * tileH, tileW, tileH, out.data());
    return Place(index);
}
// a blurred picture of a box of w x h points; at(u, v) gives its colours, u and v from 0 to 1
template <class F> Behind Bake(uint64_t key, float w, float h, float spread, F&& at) {
    const int nx = std::clamp(int(w / 9) + 1, 4, 64), ny = std::clamp(int(h / 9) + 1, 4, 48);
    static std::vector<float> across, down;
    static std::vector<ImVec4> rows, out;
    Weights(across, tileW, nx, w, spread), Weights(down, tileH, ny, h, spread);
    rows.assign(size_t(ny) * tileW, {}), out.assign(size_t(tileH) * tileW, {});
    const auto add = [](ImVec4& to, const ImVec4& q, float a) { to.x += q.x * a, to.y += q.y * a, to.z += q.z * a; };
    for (int j = 0; j < ny; j++)
        for (int i = 0; i < nx; i++) {
            const ImVec4 q = at((float(i) + .5f) / float(nx), (float(j) + .5f) / float(ny));
            for (int k = 0; k < tileW; k++) add(rows[size_t(j) * tileW + size_t(k)], q, across[size_t(k) * size_t(nx) + size_t(i)]);
        }
    for (int l = 0; l < tileH; l++)
        for (int j = 0; j < ny; j++)
            for (int k = 0; k < tileW; k++) add(out[size_t(l) * tileW + size_t(k)], rows[size_t(j) * tileW + size_t(k)], down[size_t(l) * size_t(ny) + size_t(j)]);
    return Upload(key, out);
}
template <class T> uint64_t KeyOf(const T& what) { return uint64_t(ImHashData(&what, sizeof what)) << 32 | ImHashData(&what, sizeof what, 77); }
void Picture(const Canvas& c, Box b, float r, const Scene& s, const Palette& p, ImVec2 from, float scale, bool menu) {
    Quad q = c.Make(b, r, sky.gpu->Shader("sky"));
    const Field& f = s.field;
    q.texture[0] = s.tones, q.texture[1] = s.covers;
    q.Set(0, from.x, from.y, 1 / scale, s.h).Set(1, f.cell, f.fine, 1.f / Field::mostFineX, 1.f / Field::mostFineY).Set(2, alpha(veil, menu ? veilShare : 0));
    const ImU32 colors[]{p.sky[0], p.sky[1], p.sky[2], p.glow, p.light, p.body, p.shade, p.deep, p.thin};
    for (int i = 0; i < 9; i++) q.Set(3 + i, colors[i]);
    c.Effect(q);
}
} // namespace

bool StartSky(Gpu& gpu) {
    sky.gpu = &gpu;
    const std::vector<uint8_t> empty(size_t(atlas) * atlas * 4);
    sky.tiles = gpu.Create(atlas, atlas, empty.data());
    return sky.tiles && gpu.AddShader("sky", ResourceText(SHADER_SKY)) && gpu.AddShader("pane", ResourceText(SHADER_PANE));
}
void StepSky(const Canvas& stage) {
    if (!sky.fresh && look.drift) sky.seconds += stage.ctx->dt;
    sky.fresh = false;
    look.Step(stage.ctx->dt);
    if (std::memcmp(&sky.seen, &look.now, sizeof look.now) || sky.seenBlack != look.black) sky.seen = look.now, sky.seenBlack = look.black, sky.version++;
}
bool SkyCommand(const std::vector<std::string>& words) {
    if (words.empty() || words[0] != "sky") return false;
    const float value = words.size() > 2 ? float(std::atof(words[2].c_str())) : 0;
    const std::string_view name = words.size() > 1 ? std::string_view(words[1]) : "";
    if (name == "outside") sky.outside = value != 0;
    else if (name == "blank") sky.blank = value != 0;
    else if (name == "frame") sky.seconds = double(value) / 60, sky.fresh = true;       // the moment of this frame of the recording
    else if (name == "theme") look.theme = std::clamp(int(value), 0, themeCount - 1), look.Jump();
    else if (name == "choose") look.theme = std::clamp(int(value), 0, themeCount - 1);       // as a click does it, with the change of the colours
    else if (name == "accent") look.accent = accents[std::clamp(int(value), 0, accentCount - 1)], look.Jump();
    else if (name == "black") look.black = value != 0;
    else if (name == "pixel") look.pixel = std::clamp(int(value), 2, 16);
    else if (name == "grain") look.grain = std::clamp(int(value), 2, 16);
    else if (name == "haze") look.haze = std::clamp(int(value), 1, 4);
    else if (name == "dim") look.dim = std::clamp(value, 0.f, 100.f);
    else if (name == "blur") look.blur = std::clamp(int(value), 1, 4);
    else if (name == "solid") look.solid = value != 0, look.Jump();
    return true;
}
void Sky(const Canvas& c, Box b, float r, float point) {
    const bool menu = point == 1;
    Scene& s = Find(b.w, b.h, float(menu ? look.pixel : look.grain), !menu);
    sky.scene = &s, sky.origin = c.P(b.x, b.y), sky.scale = c.z, sky.menu = menu;
    if (menu && look.black) c.Fill(b, blackGround, r);
    else Picture(c, b, r, s, look.now, {}, c.z, menu);
}
void SmallSky(const Canvas& c, Box b, float r, int theme, float point, ImVec2 shift) {
    Picture(c, b, r, Find(980, 640, 4, false), palettes[std::clamp(theme, 0, themeCount - 1)], shift, c.z * point, false);
}
void Outside(const Canvas& stage) {
    if (!sky.outside) return;
    const float w = ImGui::GetIO().DisplaySize.x / stage.z, h = ImGui::GetIO().DisplaySize.y / stage.z;
    const auto color = [](int i) { return sky.blank ? blankScreen : look.black ? black : look.around[i]; };
    stage.Gradient({0, 0, w, h / 2}, color(0), color(1), 0, 0, 1), stage.Gradient({0, h / 2, w, h / 2}, color(1), color(2), 0, 0, 1);
}

Behind Blurred(const Canvas& c, Box b) {
    if (!sky.scene) return {};
    Scene& s = const_cast<Scene&>(*sky.scene);
    const ImVec2 at = c.P(b.x, b.y);
    const float x = std::round((at.x - sky.origin.x) / sky.scale * 2) / 2, y = std::round((at.y - sky.origin.y) / sky.scale * 2) / 2;
    const float w = std::max(1.f, std::round(b.w * c.z / sky.scale)), h = std::max(1.f, std::round(b.h * c.z / sky.scale));
    const struct { float box[4]; uint64_t made; int64_t tick; const Scene* scene; } what{{x, y, w, h}, sky.version * 2 + sky.menu, s.tick, &s};
    const uint64_t key = KeyOf(what);
    if (const int known = Known(key); known >= 0) return Place(known);
    Colour(s, sky.menu);
    const Field& f = s.field;
    return Bake(key, w, h, sky.menu ? menuBlur : launcherBlur, [&](float u, float v) {
        const int i = std::clamp(int((x + u * w) / f.cell), 0, f.x - 1), j = std::clamp(int((y + v * h) / f.cell), 0, f.y - 1);
        return s.colors[size_t(j) * size_t(f.x) + size_t(i)];
    });
}
Behind BlurredAgain(const Behind& of, Box part, float w, float h, float spread, uint64_t kind, const std::function<ImVec4(ImVec4)>& change) {
    if (of.tile < 0) return {};
    const struct { float box[6]; uint64_t of, kind; } what{{part.x, part.y, part.w, part.h, w, h}, sky.tile[of.tile].key, kind};
    const uint64_t key = KeyOf(what);
    if (const int known = Known(key); known >= 0) return Place(known);
    const auto& from = sky.tile[of.tile].colors;
    return Bake(key, w, h, spread, [&](float u, float v) {
        const float x = unit(part.x + u * part.w) * (tileW - 1), y = unit(part.y + v * part.h) * (tileH - 1);
        const int i = std::min(int(x), tileW - 2), j = std::min(int(y), tileH - 2);
        const auto row = [&](int l) { return mixed(Vec(from[size_t(l) * tileW + size_t(i)]), Vec(from[size_t(l) * tileW + size_t(i) + 1]), x - float(i)); };
        return change(mixed(row(j), row(j + 1), y - float(j)));
    });
}
Behind BlurredGradient() {
    const struct { ImU32 c[3]; int kind; } what{{look.around[0], look.around[1], look.around[2]}, 1};
    const uint64_t key = KeyOf(what);
    if (const int known = Known(key); known >= 0) return Place(known);
    // the window stands in the middle of a screen of 1050 points and is 700 high
    std::vector<ImVec4> out(size_t(tileH) * tileW);
    const ImVec4 a = Vec(look.around[0]), b = Vec(look.around[1]), c = Vec(look.around[2]);
    for (int y = 0; y < tileH; y++) {
        const float t = lerp(1 / 6.f, 5 / 6.f, float(y) / (tileH - 1));
        for (int x = 0; x < tileW; x++) out[size_t(y) * tileW + size_t(x)] = t < .5f ? mixed(a, b, t * 2) : mixed(b, c, t * 2 - 1);
    }
    return Upload(key, out);
}
} // namespace fluensia
