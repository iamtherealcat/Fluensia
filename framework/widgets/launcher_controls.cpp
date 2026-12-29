#include "../headers/launcher_controls.hpp"
#include "../data/ids.h"
#include "../data/launcher_ids.h"
#include "../headers/pane.hpp"

namespace fluensia {
namespace {
constexpr Way hover{.153f, ease::cssOut}, press{.04f, ease::cssOut}, release{.095f, ease::cssOut};
constexpr Way label{.13f, ease::cssOut}, rename{.15f, ease::cssOut}, begin{.21f, ease::cssOut}, finish{.204f, ease::cssOut};
// a spring by its response in seconds and its damping ratio
struct Swing {
    float response, ratio;
    float To(const Canvas& c, ImGuiID id, float goal) const {
        if (!look.motion) c.ctx->springs[id] = {goal, 0, goal};
        const float w = 2 * pi / response;
        return c.Bounce(id, goal, w * w, 2 * ratio * w);
    }
    float At(float t) const {                   // the way from 0 to 1 after t seconds
        const float w = 2 * pi / response, wd = w * std::sqrt(1 - ratio * ratio);
        return t <= 0 ? 0 : 1 - std::exp(-ratio * w * t) * (std::cos(wd * t) + ratio * w / wd * std::sin(wd * t));
    }
};
constexpr Swing slide{.32f, .85f}, flip{.28f, .9f};
Way Paced(const Way& w) { return {look.motion ? w.seconds : 0, w.curve}; }
std::string Words(std::string_view text) {      // without its digits: a number that counts is no new text
    std::string out(text);
    std::erase_if(out, [](char k) { return k >= '0' && k <= '9'; });
    return out;
}
} // namespace

void LauncherFonts(FontSet& f) {
    const float at = f.stage * launcherScale;
    const struct { int role, file; float size, track; } faces[]{
        {type::bold30, FONT_700, 30, 0}, {type::bold22, FONT_700, 22, 0}, {type::bold17, FONT_700, 17, 0}, {type::bold15, FONT_700, 15, 0},
        {type::bold14, FONT_700, 14, 0}, {type::bold13, FONT_700, 13, 0}, {type::bold12, FONT_700, 12, 0},
        {type::semi15, FONT_600, 15, 0}, {type::semi14, FONT_600, 14, 0}, {type::semi13, FONT_600, 13, 0}, {type::semi12, FONT_600, 12, 0}, {type::semi11, FONT_600, 11, 0},
        {type::text15, FONT_500, 15, 0}, {type::text14, FONT_500, 14, 0}, {type::text13, FONT_500, 13, 0}, {type::text12, FONT_500, 12, 0},
        {type::text11, FONT_500, 11, 0}, {type::text115, FONT_500, 11.5f, 0}, {type::text105, FONT_500, 10.5f, 0},
        {type::mono13, FONT_MONO, 13, 0}, {type::mono13semi, FONT_MONO_600, 13, 0}, {type::mono12, FONT_MONO, 12, 0}, {type::mono11, FONT_MONO, 11, 0},
    };
    const float before = f.boost;
    for (const auto& a : faces) {
        f.boost = a.file == FONT_700 || a.file == FONT_MONO_600 ? before : 1.2f * before;  // thin letters have more ink in the recording
        f.Add(a.role, a.file, a.size, a.track, 0, at);
    }
    f.boost = 1.2f * before;
    f.Add(type::digits12, FONT_600, 12, 0, .65f, at);           // all digits equally wide
    f.boost = before;
}
bool LauncherShaders(Gpu& gpu) {
    return gpu.AddShader("launcher.fog", ResourceText(SHADER_FOG)) && gpu.AddShader("launcher.poster", ResourceText(SHADER_POSTER)) && gpu.AddShader("launcher.glass", ResourceText(SHADER_GLASS));
}
ImU32 Brighter(ImU32 accent) {
    ImU32 out = accent & 0xff000000;
    for (int at = 0; at < 24; at += 8) out |= std::min(255u, (accent >> at & 255) + 15) << at;
    return out;
}
float Line(const Canvas& c, float x, float y, std::string_view text, ImU32 color, int role, float align) {
    const Face& f = c.ctx->faces[size_t(role)];
    const ImFontGlyph* h = f.font ? f.font->FindGlyph('H') : nullptr;
    if (!h) return 0;
    // At rest the baseline lies on a whole pixel, the sides between two: the letters are made for that
    return c.Glide(true, false).Text(x, y - (h->Y1 - h->Y0) / 2 * f.size * f.em / f.font->FontSize, text, color, role, align);
}

void Icon(const Canvas& c, float x, float y, const Shape& shape, ImU32 color, float size, float stroke) { c.Glide(true, true).Symbol(x, y, shape, color, size, stroke); }
float Centred(const Canvas& c, float x, float y, std::string_view text, ImU32 color, int role, float align) {
    constexpr float drop = .383f;               // baseline below the middle of a line of Manrope, em
    return Line(c, x, y + drop * c.ctx->faces[size_t(role)].size, text, color, role, align);
}

// ---------------------------------------------------------------- controls
bool Capsule(const Canvas& at, ImGuiID id, Box b, std::string_view text, const Shape* icon, Tone tone, bool on, float progress) {
    const bool busy = progress >= 0, accent = tone == Tone::Accent, able = on && !busy;
    const bool clicked = able && at.Click(id, b);
    const bool over = on && at.Hot(b), down = able && at.ctx->pressed == id && over && ImGui::IsMouseDown(0);
    const float lit = at.Go(sub(id, 1), over && !down, Paced(hover));      // held down it loses the light of the pointer
    const float size = 1 - .012f * at.Go(sub(id, 2), down, Paced(down ? press : release));
    const float work = at.Go(sub(id, 3), busy, Paced(busy ? begin : finish));
    // pressed, it shrinks about its middle
    const Canvas c = size < 1 ? at.At(b.Center().x, b.Center().y).Scaled(size).At(-b.Center().x, -b.Center().y).Moving() : at;
    const ImU32 full = accent ? mix(look.tone, Brighter(look.tone), lit) : ink::w(lerp(.08f, .09f, lit));
    const float rest = (accent ? lerp(on ? 1.f : .4f, .45f, work) : on ? 1.f : .5f);
    c.Fill(b, alpha(full, rest), b.h / 2);
    if (busy && progress > 0) {                 // the border between both parts is straight
        const Clip part(c, {b.x, b.y, b.w * unit(progress), b.h});
        part.Fill(b, alpha(accent ? full : ink::w(.16f), work), b.h / 2);
    }
    const ImU32 words = accent ? alpha(look.ink, on ? 1.f : .4f) : on ? ink::t1 : ink::t3;
    auto& last = at.ctx->texts[sub(id, 5)];
    if (Words(last) == Words(text)) at.ctx->texts[sub(id, 4)] = std::string(text);
    last = text;
    Swap(c, sub(id, 4), text, rename, [&](const Canvas& q, std::string_view what) {
        const float wide = q.Width(what, type::semi14), left = b.Center().x - (wide + (icon ? 24 : 0)) / 2;
        if (icon) Icon(q, left + 8, b.Center().y, *icon, words, 16);
        Centred(q, left + (icon ? 24 : 0), b.Center().y, what, words, type::semi14);
    });
    return clicked;
}
bool Round(const Canvas& c, ImGuiID id, float x, float y, float size, const Shape& icon, float iconSize, ImU32 fill) {
    const Box b = Box::Around({x, y}, size, size);
    const float lit = c.Go(sub(id, 1), c.Hot(b), Paced(hover));
    c.Disc(x, y, size / 2, fill);
    if (lit > 0) c.Disc(x, y, size / 2, ink::w(.06f * lit));
    Icon(c, x, y, icon, ink::t1, iconSize);
    return c.Click(id, b);
}
constexpr float between = 2;                    // two parts
float SegmentsWidth(const Canvas& c, std::span<const std::string_view> parts) {
    float all = 4 + between * float(std::max<size_t>(parts.size(), 1) - 1);
    for (const auto part : parts) all += c.Width(part, type::semi13) + 24;
    return all;
}
bool Segments(const Canvas& c, ImGuiID id, Box b, std::span<const std::string_view> parts, int& chosen, bool glass) {
    if (glass) Pane(c, b, 10);
    else c.Fill(b, ink::w(.062f), 10);
    const bool even = b.w > SegmentsWidth(c, parts) + 3;
    const auto wide = [&](size_t i) { return even ? (b.w - 4 + between) / float(parts.size()) - between : c.Width(parts[i], type::semi13) + 24; };
    chosen = std::clamp(chosen, 0, std::max(0, int(parts.size()) - 1));
    const int before = chosen;
    float x = b.x + 2, left = x, right = x;
    for (size_t i = 0; i < parts.size(); x += wide(i) + between, i++) {
        if (c.Click(sub(id, 10 + int(i)), {x, b.y, wide(i), b.h})) chosen = int(i);
        if (int(i) == chosen) left = x - b.x, right = left + wide(i);
    }
    left = slide.To(c, sub(id, 1), left), right = slide.To(c, sub(id, 2), right);
    c.Fill({b.x + left, b.y + 2, right - left, b.h - 4}, ink::w(.14f), 8);
    x = b.x + 2;
    for (size_t i = 0; i < parts.size(); x += wide(i) + between, i++) {
        // the pointer changes nothing, only a word that is held down gets darker
        const bool held = c.ctx->pressed == sub(id, 10 + int(i)) && ImGui::IsMouseDown(0) && c.Hot({x, b.y, wide(i), b.h});
        const ImU32 word = mix(ink::t2, ink::t1, c.Go(sub(id, 30 + int(i)), int(i) == chosen, Paced(label)));
        Centred(c, x + wide(i) / 2, b.Center().y, parts[i], alpha(word, held ? .75f : 1), type::semi13, .5f);
    }
    return chosen != before;
}
bool Toggle(const Canvas& c, ImGuiID id, float x, float y, bool& on) {
    const Box b{x, y, 40, 24};
    const bool clicked = c.Click(id, b);
    if (clicked) on = !on;
    const float p = flip.To(c, sub(id, 1), on), shown = unit(p), lit = c.Go(sub(id, 2), c.Hot(b), Paced(hover));
    c.Fill(b, mix(ink::w(.125f + .03f * lit), mix(look.tone, Brighter(look.tone), lit), shown), 12);
    c.Disc(x + 12 + 16 * p, y + 12, 9, mix(ink::w(.62f), hex(0x0d0b0e), shown));
    return clicked;
}
float Chip(const Canvas& c, float x, float y, std::string_view text, ImU32 color, ImU32 fill) {
    const float wide = c.Width(text, type::semi11) + 16;
    c.Fill({x, y, wide, 20}, fill, 6);
    Centred(c, x + 8, y + 10, text, color, type::semi11);
    return wide;
}
void Bar(const Canvas& c, Box b, float part, float time) {
    constexpr float step = 28.8f, speed = 60, first = 16.6f, beat = .05f;       // between two dots; units per second; where one is at the start; seconds between two pictures
    c.Fill(b, ink::w(.1f), b.h / 2);
    const float wide = std::max(b.h, b.w * unit(part));         // a dot at the start
    c.Fill({b.x, b.y, wide, b.h}, ink::t1, b.h / 2);
    const float t = std::floor(time / beat + .01f) * beat, way = t * speed + first, round = std::floor(way / step);
    const Clip inside(c, {b.x, b.y, wide, b.h});
    for (int i = 0; float(i) * step < wide; i++) {
        const float own = float(i) - round, x = way + own * step, end = wide - x;
        if (end < 0) break;
        // before the end of the bar a dot swells and is gone
        const float rest = unit(end / 12), swell = 1 + .9f * (1 - rest), shown = smooth(rest * 1.4f) * unit(x / 6);
        inside.Disc(b.x + x, b.Center().y + 1.64f * std::sin(4.55f * own - 2.2f * t + 5.08f), (2.42f + .45f * std::sin(2.52f * own + .67f)) * swell, ink::k(.34f * shown));
    }
}
namespace {
// A digit leaves upwards while the next one comes from below. When they change faster than that, only a blur of them is seen
constexpr Swing travel{.305f, .75f}, appear{.3f, .93f};
constexpr float hold = .118f, gone = .4f;       // a digit waits for the one before it; after this long nothing is left of it
struct Reel {
    struct { char is = 0; float age = 0, left = -1; } past[12];     // seconds since it came, and since it left (-1: it is there)
    size_t last = 0;
    float held = 0;                             // it stands still this long, because the digit before it has changed
    double drawn = -1;
};
std::unordered_map<ImGuiID, Reel> reels;
}
void Percent(const Canvas& c, ImGuiID id, float x, float y, int value, ImU32 color, int role, float late) {
    const float wide = c.Width("0", role);
    Line(c, x - wide, y - late, "%", color, role);
    const std::string text = std::to_string(value);
    bool turned = false, longer = false;        // the digit before this one has changed; it is new
    for (int i = 2; i >= 0; i--) {
        const char want = i < int(text.size()) ? text[text.size() - 1 - size_t(i)] : ' ';
        Reel& r = reels[sub(id, i)];
        const double now = c.ctx->clock;
        if (r.drawn < 0 || now - r.drawn > .2f || now < r.drawn || !look.motion) r = {}, r.past[0] = {want, 9, -1};
        r.drawn = now;
        for (auto& d : r.past) d.age += c.ctx->dt, d.left = d.left < 0 ? -1 : d.left + c.ctx->dt;
        const auto next = [&](char is) { r.past[r.last].left = 0, r.last = (r.last + 1) % std::size(r.past), r.past[r.last] = {is, 0, -1}; };
        if (turned) r.held = hold;
        if (longer) next(' ');
        turned = longer = false;
        if ((r.held -= c.ctx->dt) <= 0 && want != r.past[r.last].is) turned = true, longer = r.past[r.last].is == ' ' && i > 0, next(want);
        for (const auto& d : r.past) {
            const bool there = d.left < 0;
            if (d.is <= ' ' || d.left > gone) continue;
            const float at = x - wide * float(i + 2);
            const std::string_view what(&d.is, 1);
            if (there && d.age > .5f) { Line(c, at, y, what, color, role); continue; }
            // Both ways run at the same time: a digit that has to go again is still on its way in. It is smaller and out of focus meanwhile
            const float in = travel.At(d.age), out = there ? 0 : travel.At(d.left), clear = unit(appear.At(d.age)), rest = there ? 1 : std::pow(1 - unit(appear.At(d.left)), .78f);
            const float soft = 3.2f * std::abs(1 - in), off = there ? 0 : 3.4f * out + 3.3f * (1 - clear);
            const Box cell{at - 8, y - 22, wide + 16, 34};
            c.Begin();
            Line(c, at, y, what, color, role);
            c.End({.box = cell, .opacity = clear * rest, .blur = std::sqrt(soft * soft + off * off), .scale = (.5f + .5f * clear) * (.5f + .5f * std::sqrt(rest)),
                   .pivot = {at + wide / 2, y - .355f * c.ctx->faces[size_t(role)].size}, .shift = {0, 5.9f * (1 - in) - 4.8f * out}});
        }
    }
}

// ---------------------------------------------------------------- glass over the page
void Cover(const Canvas& c, Box b, float r) {
    if (!c.ctx->gpu) return;
    c.ctx->gpu->Snapshot(c.dl, 6 * c.z);        // the shader makes the wide blur out of it
    Quad q = c.Make(b, r, c.ctx->gpu->Shader("launcher.glass"));
    const ImVec2 from = c.P(b.x, b.y), to = c.P(b.Right(), b.Bottom());
    q.Set(0, .617f, .877f, 4.5f / 255, 60 * c.z).Set(1, from.x, from.y, to.x, to.y);
    c.Effect(q);
}
void DeepPane(const Canvas& c, Box b, float r) {
    const Behind g = BlurredGradient();
    if (!c.ctx->gpu || !g.texture) return;
    Quad q = c.Make(b, r, c.ctx->gpu->Shader("launcher.fog"));
    q.texture[0] = g.texture;
    const auto x = [&](float at) { return lerp(g.from.x, g.to.x, at / 1000); };
    const auto y = [&](float at) { return lerp(g.from.y, g.to.y, at / 700); };
    constexpr float light = .261f, colour = .620f, grey = 14.6f;
    q.Set(0, light, colour, grey / 255, 1).Set(1, x(b.x), y(b.y), x(b.Right()), y(b.Bottom()));
    c.Effect(q);
    Lay(c, {0, 0, 1000, 700}, g, light, colour, grey);      // for the plate of the field
}
void Haze(const Canvas& c, float amount) {
    if (!c.ctx->gpu || amount <= 0) return;
    // As soft as this (56 pixels) one blur would show the steps between its samples: the second one works on the result of the first
    constexpr Box window{0, 0, 1000, 700};
    const auto cover = [&](float light, float colour, float grey) {
        Quad q = c.Make(window, -28, c.ctx->gpu->Shader("launcher.fog"));
        q.Set(0, light, colour, grey / 255);
        c.Effect(q);
    };
    c.ctx->gpu->Snapshot(c.dl, 46 * c.z);
    c.Begin();
    cover(1, 1, 0);
    c.ctx->gpu->Snapshot(c.dl, 72 * c.z);
    cover(.46f, .70f, 12);
    c.End({.box = window, .opacity = amount});
}

// ---------------------------------------------------------------- toast
namespace {
struct {
    std::string text;
    const Shape* icon = nullptr;
    float age = 1e9f;                           // seconds since the text was set
    bool fresh = false, on = false;             // it was not there before; it is shown
} toast;
constexpr float toastLife = 2.47f;
constexpr Swing toastIn{.35f, .83f}, toastWide{.3f, .86f};
constexpr Way toastShow{.217f, ease::cssOut}, toastHide{.226f, ease::cssOut}, toastDrop{.26f, ease::cssOut}, toastSwap{.18f, ease::cssOut};
}
void ShowToast(Context&, std::string text, const Shape* icon) {
    toast.fresh = !toast.on;
    toast.text = std::move(text), toast.icon = icon, toast.age = 0, toast.on = true;
}
void HideToast() { toast.on = false; }
void DrawToast(const Canvas& stage, float lift) {
    const Canvas c = stage.In("toast");
    const ImGuiID rise = c.Id("rise"), show = c.Id("show"), drop = c.Id("drop"), wide = c.Id("wide");
    if (toast.on && (toast.age += c.ctx->dt) > toastLife) toast.on = false;
    const float width = c.Width(toast.text, type::semi14) + 64;
    if (toast.fresh) toast.fresh = false, c.ctx->springs[rise] = {1, 0, 1}, c.ctx->springs[wide] = {width, 0, width}, c.ctx->texts.erase(c.Id("words"));
    const float in = toastIn.To(c, rise, 0), seen = c.Go(show, toast.on, Paced(toast.on ? toastShow : toastHide));
    const float out = c.Go(drop, !toast.on, Paced(toast.on ? Way{0, ease::cssOut} : toastDrop)), w = toastWide.To(c, wide, width);
    const float up = c.Ease(c.Id("lift"), lift, 14);
    if (seen <= 0) return;
    const Canvas q = c.At(500.2f, 656 + 14.2f * in + 16.5f * out - up).Moving(in != 0 || out > 0 || up != lift).Fade(seen);
    const Box b{-w / 2, -20, w, 40};
    q.Shadow(b, 20, 10, ink::k(.24f), {0, 6});
    Cover(q, b, 20);
    const Box pill{b.x + 36, -16, w - 40, 32};
    q.Fill(pill, look.tone, 16);
    static const Shape* shown[2]{};             // the icons go along with their words
    if (shown[1] != toast.icon) shown[0] = shown[1], shown[1] = toast.icon;
    Swap(q, c.Id("words"), toast.text, toastSwap, [&](const Canvas& k, std::string_view words) {
        const Shape* icon = words == toast.text ? shown[1] : shown[0];
        if (icon) Icon(k, b.x + 19.8f, 0, *icon, ink::t1, 16);
        Centred(k, pill.x + 11.9f, 0, words, look.ink, type::semi14);
    });
}
} // namespace fluensia
