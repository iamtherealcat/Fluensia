#include "../headers/workshop_parts.hpp"
#include "../data/ids.h"
#include "../data/launcher_ids.h"
#include "../data/workshop_ids.h"
#include "../headers/clouds.hpp"
#include "../headers/launcher.hpp"
#include "../headers/pane.hpp"

namespace fluensia {
void WorkshopFonts(FontSet& f) {
    const float at = f.stage * launcherScale;       // made anew when the window is enlarged
    const struct { int role, file; float size; } faces[]{
        {type::text135, FONT_500, 13.5f}, {type::text20, FONT_500, 20}, {type::text56, FONT_500, 56}, {type::mono127, FONT_MONO, 12.7f},
        {type::heavy26, FONT_800, 26}, {type::bold36, FONT_700, 36},
    };
    const float before = f.boost;
    for (const auto& a : faces) {
        f.boost = a.file == FONT_500 || a.file == FONT_MONO ? 1.2f * before : before;      // like the thin letters of the launcher
        f.Add(a.role, a.file, a.size, 0, 0, at);
    }
    f.boost = before;
}
bool WorkshopShaders(Gpu& gpu) {
    return gpu.Shader("bubbles") >= 0
        || (gpu.AddShader("bubbles", ResourceText(SHADER_BUBBLES)) && gpu.AddShader("workshop.frost", ResourceText(SHADER_WORKSHOP_FROST)));
}

namespace lnc::icon {
const Shape map{24, 24, {
    {"M8.16 8.64 A.94 .94 0 1 1 10.04 8.64 A.94 .94 0 1 1 8.16 8.64 Z", 0},
    {"M7.6 2 L16.4 2 A5.6 5.6 0 0 1 22 7.6 L22 16.4 A5.6 5.6 0 0 1 16.4 22 L7.6 22 A5.6 5.6 0 0 1 2 16.4 L2 7.6 A5.6 5.6 0 0 1 7.6 2 Z "
     "M6.51 10.14 A2.99 2.99 0 1 1 11.69 10.14 C11.34 11.44 10.2 12.33 9.1 12.68 C8 12.33 6.86 11.44 6.51 10.14 Z M6.95 21.1 L21.47 6.53 M14 14.03 L19.56 19.63", 1.35f},
}};
const Shape back = Outline(1.5f, "M15.17 3.42 L7.02 11.95 L15.17 20.38"), next = Outline(1.5f, "M8.72 3.34 L16.87 12.02 L8.72 20.65");
const Shape heart = Outline(1.5f, "M12 20.3 C9.2 18.5 3 14.3 3 8.9 A4.7 4.7 0 0 1 12 6.9 A4.7 4.7 0 0 1 21 8.9 C21 14.3 14.8 18.5 12 20.3 Z");
const Shape heartFilled = Outline(0, "M12 20.9 C9 19 2.4 14.6 2.4 8.9 A5 5 0 0 1 12 6.1 A5 5 0 0 1 21.6 8.9 C21.6 14.6 15 19 12 20.9 Z");
const Shape cloud = Outline(1.5f, "M7.2 19 A5.2 5.2 0 0 1 6.4 8.7 A6.3 6.3 0 0 1 18.3 9.9 A4.6 4.6 0 0 1 17.6 19 Z");
const Shape sound = Outline(1.5f, "M3 9.6 V14.4", "M7.5 6 V18", "M12 2.8 V21.2", "M16.5 7.2 V16.8", "M21 9.6 V14.4");
const Shape percent = Outline(2.2f, "M4.9 7.1 A2.6 3.65 0 1 1 10.1 7.1 A2.6 3.65 0 1 1 4.9 7.1 Z", "M13.9 16.9 A2.6 3.65 0 1 1 19.1 16.9 A2.6 3.65 0 1 1 13.9 16.9 Z", "M5 20.4 L19 3.6");
const Shape signOut = Outline(1.5f, "M11.74 2.98 A8.98 8.98 0 0 0 11.74 20.93", "M9.7 11.95 L21.19 11.95", "M18.34 9.11 L21.19 11.95 L18.34 14.8");
}

namespace {
// The clouds of the small pictures at the one moment they show. In the large sky a puff grows while it drifts into a hill; here only
// those are left that have at least half of their size, so that no loose ones float above the skyline
void Stand(Field& field, ImVec2 size, float cell) {
    constexpr float moment = -17, least = .5f, margin = .13f;       // seconds; part of the full size; heights
    const float w = size.x / size.y;
    const Weather& drifting = w > 2 ? menuSheets : launcherSheets;  // the clouds of the launcher repeat too soon for a wide picture
    std::vector<Sheet> sheets(drifting.sheets.begin(), drifting.sheets.end());
    std::vector<Streak> streaks(drifting.streaks.begin(), drifting.streaks.end());
    std::vector<std::vector<Puff>> puffs(sheets.size());
    for (size_t i = 0; i < sheets.size(); i++) {
        Sheet& s = sheets[i];
        for (Puff p : s.puffs)
            for (p.x = std::fmod(p.x - moment * s.speed + margin, s.period) - margin; p.x < w + margin; p.x += s.period) {
                const float at = unit(p.x / w) * float(s.line.size() - 1);
                const size_t k = std::min(size_t(at), s.line.size() - 2);
                if (p.y - lerp(s.line[k], s.line[k + 1], at - float(k)) >= least * s.soft) puffs[i].push_back(p);
            }
        s.puffs = puffs[i], s.speed = 0, s.period = w + 1;
    }
    for (Streak& s : streaks) s.x -= moment * streakSpeed;
    field.Paint(size.x, size.y, cell, 0, {sheets, streaks});
    // the small pictures have no lightest dots
    constexpr uint8_t plain = 51;               // code of the tone 0
    for (uint8_t& tone : field.tones) if (tone) tone = std::max(tone, plain);
}
} // namespace
void StillSky(const Canvas& c, Box b, float r, const Palette& p, float cell, ImVec2 whole, ImVec2 from) {
    struct Scene { Field field; ImTextureID tones = 0, covers = 0; };
    static std::map<std::array<float, 3>, Scene> scenes;
    auto* gpu = c.ctx->gpu;
    if (!gpu) return;
    if (whole.x <= 0) whole = {b.w, b.h};
    const auto [it, fresh] = scenes.try_emplace({whole.x, whole.y, cell});
    auto& [field, tones, covers] = it->second;
    if (fresh) {
        Stand(field, whole, cell);
        tones = gpu->Create(field.x, field.y, field.tones.data()), covers = gpu->Create(field.fineX, field.fineY, field.covers.data());
    }
    const ImU32 colors[]{p.sky[0], p.sky[1], p.sky[2], p.glow, p.light, p.body, p.shade, p.deep, p.thin};
    Quad q = c.Make(b, r, gpu->Shader("sky"));
    q.texture[0] = tones, q.texture[1] = covers;
    q.Set(0, from.x, from.y, 1 / c.z, whole.y).Set(1, field.cell, field.fine, 1.f / float(field.fineX), 1.f / float(field.fineY));
    for (int i = 0; i < 9; i++) q.Set(3 + i, colors[i]);
    c.Effect(q);
}

Canvas Held(const Canvas& c, ImGuiID id, Box b) {
    const bool down = c.ctx->pressed == id && c.Hot(b) && ImGui::IsMouseDown(0);
    const float k = 1 - glide::give * glide::Go(c, sub(id, "held"), down, down ? glide::press : glide::release);
    return k < 1 ? c.At(b.Center().x, b.Center().y).Scaled(k).At(-b.Center().x, -b.Center().y).Moving() : c;
}

void Bubbles(const Canvas& c, ImGuiID id, Box filled, ImU32 color, float speed) {
    constexpr float gap = 2.4f, steps = 20;     // in heights of the bar; the picture is renewed 20 times a second
    const ImGuiID place = sub(id, "place"), number = sub(id, "number"), last = sub(id, "tick");
    const float tick = float(std::fmod(std::floor(c.ctx->clock * steps), 1e6));
    float x = c.Get(place), n = c.Get(number);
    if (const float passed = tick - c.Get(last, tick); passed != 0 && look.motion) x += speed * std::clamp(passed, 0.f, 4.f) / steps / filled.h;
    if (x >= gap) x -= gap, n -= 1;
    c.Set(place, x), c.Set(number, n), c.Set(last, tick);
    Quad q = c.Make(filled, filled.h / 2, c.ctx->gpu ? c.ctx->gpu->Shader("bubbles") : -1);
    c.Effect(q.Set(0, color).Set(1, x, n, look.motion ? tick / steps : 0));
}

namespace {
void Frost(const Canvas& c, Box b, float r, Box mirror, ImU32 plate, float sigma, float colour) {
    if (!c.ctx->gpu) return;
    const ImVec2 from = c.P(mirror.x, mirror.y), to = c.P(mirror.Right(), mirror.Bottom());
    Quad q = c.Make(b, r, c.ctx->gpu->Shader("workshop.frost"));
    c.Effect(q.Set(0, plate).Set(1, from.x, from.y, to.x, to.y).Set(2, sigma * c.z, colour));
}
} // namespace
void Frosted(const Canvas& c, Box b, float r, Box page) {
    Frost(c, b, r, page.Grow(-14), alpha(plateColour, .42f), 57, 1.2f);      // near its edge the kept picture already holds some of the surroundings
}
void PaneOver(const Canvas& c, Box b, float r) {
    if (look.haze != 1) return Pane(c, b, r);
    Keep(c, 30);
    Frost(c, b, r, b.Grow(-6), hex(0x212121, .449f), 70, 1.59f);
}

void Tag(const Canvas& c, Box b, float r, Box picture) {
    Keep(c, 12);
    Frost(c, b, r, picture.Grow(-2), hex(0x413f3d, .48f), 20, 1.69f);
}

bool Track(const Canvas& c, ImGuiID id, Box bar, float part, float& at) {
    constexpr float knob = 20;
    const float from = bar.x + knob / 2, way = bar.w - knob;
    const ImGuiID place = sub(id, "place"), start = sub(id, "start");
    const bool before = c.ctx->active == id, held = c.Drag(id, bar.Grow(0, 8));
    if (held) at = unit((c.Mouse().x - from) / way);
    if (held && !before) c.Set(start, c.Mouse().x);
    // It glides to the pointer that has gripped it, and to its value when it is let go; a pointer that moves takes it along at once
    if (held && c.Mouse().x != c.Get(start)) c.Set(start, -1), c.Put(place, at);
    const float x = from + way * glide::Go(c, place, held ? at : part, glide::knob);
    c.Fill(bar, ink::w(.12f), bar.h / 2);
    const Box filled{bar.x, bar.y, x - bar.x, bar.h};
    c.Fill(filled, ink::w(.57f), bar.h / 2);
    Bubbles(c, id, filled, ink::k(.34f), 94.3f - 64.2f * filled.w / bar.w);
    c.Disc(x, bar.Center().y, knob / 2, look.tone);
    return held;
}

namespace {
// a character of a rolling text: its place, and whether the other text has the same one there
struct Letter { std::string_view text; float x = 0; bool stays = false; float other = 0; };
std::vector<Letter> Letters(const Canvas& c, std::string_view text, std::string_view other, int role) {
    std::vector<Letter> out;
    size_t from = 0, there = 0;                 // starts of the words in both texts
    while (from < text.size()) {
        const auto word = text.substr(from, text.find(' ', from) - from), twin = there < other.size() ? other.substr(there, other.find(' ', there) - there) : std::string_view();
        const bool number = !word.empty() && word[0] >= '0' && word[0] <= '9';
        for (size_t i = 0, n = 1; i < word.size(); i += n, n = 1) {
            while (i + n < word.size() && (word[i + n] & 0xc0) == 0x80) n++;
            const bool same = number ? i < twin.size() && twin[i] == word[i] : word == twin;
            out.push_back({text.substr(from + i, n), c.Width(text.substr(0, from + i), role), same, same ? c.Width(other.substr(0, there + i), role) : 0});
        }
        out.push_back({});                      // the space takes a step of the time as well
        from += word.size() + 1, there += twin.size() + 1;
    }
    return out;
}
} // namespace
float Roll(const Canvas& c, ImGuiID id, float x, float y, std::string_view text, ImU32 color, int role, const glide::Rolling& roll) {
    const ImGuiID last = sub(id, 1), age = sub(id, 2), way = sub(id, 3);
    auto& texts = c.ctx->texts;
    if (!texts.contains(id)) texts[id] = std::string(text), c.Set(age, 1e3f);
    if (texts[id] != text) {
        const std::string before = texts[id];
        // a number that gets smaller rolls downwards, everything else upwards
        const bool counts = text.substr(0, text.find(' ')).find_first_not_of("0123456789") == std::string_view::npos;
        c.Set(way, counts && std::atoi(before.c_str()) > std::atoi(std::string(text).c_str()) ? 1.f : -1.f), c.Set(age, roll.lead);
        texts[last] = before, texts[id] = std::string(text);
    }
    const float t = c.Get(age), wide = c.Width(text, role), size = c.ctx->faces[size_t(role)].size;
    c.Set(age, t + c.ctx->dt);
    if (!look.motion || t > 1) { Line(c, x, y, text, color, role); return wide; }
    const float middle = .36f * size, soft = glide::rollBlur * size;
    for (const bool old : {true, false}) {
        const auto letters = old ? Letters(c, texts[last], text, role) : Letters(c, text, texts[last], role);
        float turn = -1;
        for (const Letter& l : letters) {
            turn += !l.stays;
            if (l.text.empty() || (old && l.stays)) continue;
            if (l.stays) { Line(c.Moving(), x + lerp(l.other, l.x, glide::fade.At(t)), y, l.text, color, role); continue; }
            const float p = unit(glide::fade.At(t - roll.step * turn - (old ? 0 : roll.late))), off = old ? p : 1 - p, seen = std::pow(1 - off, 1.3f);
            if (seen <= .01f) continue;
            const float up = l.text[0] >= '0' && l.text[0] <= '9' ? c.Get(way) : -1, half = c.Width(l.text, role) / 2;     // words always go upwards
            const float down = up * glide::rollWay * size * (old ? off : -off), k = lerp(1, glide::rollSize, off);
            const Canvas at = c.At(x + l.x + half, y - middle).Moving();
            if (off < .05f) { at.At(0, down).Scaled(k).Text(-half, 0, l.text, alpha(color, seen), role); continue; }
            if (size > 20) {                    // large ones are blurred for real
                c.Begin();
                Canvas plain = at;
                plain.opacity = 1;
                plain.Text(-half, 0, l.text, color, role);
                at.End({.box = {-half - size, -size, 2 * (half + size), 2 * size}, .opacity = seen, .blur = 1.4f * soft * off, .scale = k, .shift = {0, down}});
                continue;
            }
            const Canvas q = at.At(0, down).Scaled(k);
            for (int j = 0; j < 5; j++) q.Text(-half + soft * off * float((j == 1) - (j == 2)), soft * off * float((j == 3) - (j == 4)), l.text, alpha(color, seen * (j ? .19f : .34f)), role);
        }
    }
    return wide;
}

std::vector<std::string> Balanced(std::vector<std::string> lines) {
    if (lines.size() < 2 || lines.back().find(' ') != std::string::npos) return lines;
    auto& above = lines[lines.size() - 2];
    if (const size_t cut = above.rfind(' '); cut != std::string::npos && above.find(' ') != cut)
        lines.back().insert(0, above.substr(cut + 1) + " "), above.erase(cut);
    return lines;
}

void Masked(const Canvas& c, float x, float y, std::string_view text, ImU32 color, int role) {
    constexpr std::string_view bullet = "•";
    const float cell = c.Width("0", role), size = c.ctx->faces[size_t(role)].size;
    std::string plain;
    int count = 0;
    for (size_t i = 0, n = 1; i < text.size(); i += n, count++, n = 1) {
        while (i + n < text.size() && (text[i + n] & 0xc0) == 0x80) n++;
        const auto letter = text.substr(i, n);
        if (letter == bullet) c.Disc(x + (float(count) + .5f) * cell, y - .3f * size, .217f * size, color), plain += ' ';
        else plain += letter;
    }
    Line(c, x, y, plain, color, role);
}
void Label(const Canvas& c, float x, float y, std::string_view title, std::string_view about) {
    Line(c, x, y, title, ink::t1, type::text14);
    Line(c, x, y + 20, about, ink::t2, type::text12);
}
} // namespace fluensia
