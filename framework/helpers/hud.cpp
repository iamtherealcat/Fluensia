#include "../headers/hud.hpp"
#include "../settings/motion.hpp"
#include "../settings/options.hpp"
#include "../settings/words.hpp"
#include "../settings/workshop_content.hpp"
#include "../headers/pictures.hpp"
#include "../headers/controls.hpp"
#include "../headers/icons.hpp"

namespace fluensia {
namespace {
constexpr float loop = 15, inset = 12, middleX = Hud::width / 2, middleY = Hud::height / 2;
constexpr float pad = 9.6f, line = 20.2f, chipH = 14.3f, round = 9;         // of the small windows, at "Масштаб окон" 110 %
constexpr ImU32 ground = hex(0x0A0A0A), signal = hex(0xDC1030), salmon = hex(0xF28C85);

// values that lie evenly on the loop, with a smooth curve through them
template <size_t n> float Along(const float (&v)[n], float t) {
    const float at = (t / loop - std::floor(t / loop)) * float(n), f = at - std::floor(at);
    const int i = int(at);
    const auto k = [&](int o) { return v[size_t((i + o + int(n)) % int(n))]; };
    const float a = k(-1), b = k(0), c = k(1), d = k(2);
    return b + .5f * f * (c - a + f * (2 * a - 5 * b + 4 * c - d + f * (3 * (b - c) + d - a)));
}
constexpr float rate[]{4.3f, 4.2f, 3.6f, 1.5f, .3f, .4f, .4f, -1.1f, -3.4f, -4.3f, -2.9f, -.1f, 1.8f, 2.4f, 2.3f, 1, -.6f, -.5f, -1.6f, -3.4f, -4, -2, 1, 3.2f, 3.1f, 1.9f, 1.6f, 2.1f, 2.9f, 3.8f};       // the line, downwards
constexpr float frames[]{132.7f, 132.3f, 132.6f, 133.4f, 134.6f, 136, 137.4f, 138.8f, 139.8f, 140.3f, 140.2f, 139.4f, 137.6f, 137.1f, 138, 137.2f, 136.9f, 137, 137.4f, 138, 138.7f, 139.4f, 140, 140.4f, 140.4f, 140.1f, 139.2f, 137.7f, 136.2f, 133.9f};
constexpr float speed[]{256.3f, 255.7f, 254.9f, 254.1f, 253.3f, 252.5f, 251.7f, 251.1f, 250.6f, 250.3f, 250.2f, 250.4f, 251, 254.6f, 256.3f, 254.8f, 253.7f, 253.1f, 252.8f, 252.9f, 253.2f, 253.7f, 254.3f, 255, 255.7f, 256.3f, 256.7f, 257, 257, 256.8f};
constexpr float ping[]{34.3f, 33.8f, 33.1f, 32.3f, 31.5f, 30.7f, 30, 29.4f, 28.9f, 28.6f, 28.5f, 28.7f, 29.2f, 29.8f, 30.2f, 30.7f, 31.3f, 31.8f, 32.3f, 32.8f, 33.2f, 33.6f, 34, 34.3f, 34.6f, 34.8f, 34.9f, 35, 35, 34.8f};
constexpr float spread[]{.44f, .41f, .39f, .37f, .37f, .37f, .37f, .37f, .37f, .36f, .36f, .34f, .31f, .36f, .42f, .47f, .52f, .56f, .6f, .63f, .65f, .66f, .67f, .67f, .67f, .65f, .63f, .6f, .55f, .49f};
struct Enemy { float angle[10], away[10]; };                                // degrees, metres
constexpr Enemy enemies[]{
    {{190.4f, 186.4f, 179.7f, 174.1f, 173.8f, 173.9f, 173.4f, 175.9f, 180.5f, 186.3f}, {10.2f, 9.2f, 8, 7.5f, 8.3f, 9.4f, 9.9f, 10, 9.9f, 10}},
    {{7.6f, -3, -11.3f, -12.8f, -3.1f, .9f, 5, 12.3f, 17.2f, 13.9f}, {16.4f, 12.6f, 8.8f, 5.9f, 5, 5.6f, 9.6f, 14.7f, 18.8f, 19.8f}},
    {{149, 150, 149.5f, 147.5f, 144.1f, 141.2f, 142.3f, 142.3f, 143.2f, 147}, {37.9f, 35.5f, 31.9f, 27.9f, 24.1f, 21.6f, 24.8f, 30.3f, 35.8f, 39}},
    {{88.1f, 80.3f, 71.3f, 67.6f, 75.6f, 80, 77.9f, 78.4f, 81.5f, 87.3f}, {14.8f, 19.2f, 24.2f, 29, 32.9f, 35.3f, 30, 21.9f, 14.4f, 11.2f}}};

float Between(float t, float from, float to, float soft = .2f) { return std::min(unit((t - from) / soft), unit((to - t) / soft)); }     // 1 from `from` to `to`
const Row& At(const std::vector<Page>& p, int page, int group, int row) { return p[size_t(page)].tabs[0].groups[size_t(group)].rows[size_t(row)]; }

// one of the windows: it comes and goes like every small window, corner is the one it stays at
template <class Show> void Shown(const Canvas& c, const char* name, bool on, ImVec2 corner, Show show) {
    const float t = c.Go(c.Id(name), on ? 1.f : 0.f, motion::Pace{motion::pop.seconds, motion::pop.curve});
    if (t <= 0) return;
    const Canvas k = c.At(corner.x, corner.y).Scaled(windowScale / 1.1f).In(name);
    if (t >= 1) return show(k);
    c.Begin();
    show(k);
    c.End({.box = {0, 0, Hud::width, Hud::height}, .opacity = t, .scale = lerp(.96f, 1, t), .pivot = corner});
}
// head of a window: picture, title, number; the rows begin below its line
void Head(const Canvas& c, float w, float h, const Shape& shape, std::string_view title, int count) {
    c.Fill({0, 0, w, h}, ground, -round);
    c.Symbol(15.8f, 10.9f, shape, Ink(.6f), 15.3f);
    c.Text(27.4f, 10.9f, Word(title), Ink(.6f), fSmall);
    const std::string n = std::to_string(count);
    const float nw = c.Width(n, fKey) + 11;
    c.Fill({w - pad - nw, 10.9f - chipH / 2, nw, chipH}, Ink(.08f), -4.5f);
    c.Text(w - pad - nw / 2, 10.9f, n, Ink(.6f), fKey, .5f);
    c.Fill({pad, 21.4f, w - 2 * pad, 1}, Ink(.055f));
}
void Spot(const Canvas& c, float x, float y, float r, float angle, ImU32 color) {       // a small arrow head
    const auto at = [&](float turn, float out) { const float a = (angle + turn) * pi / 180; return c.P(x + std::cos(a) * out, y + std::sin(a) * out); };
    c.dl->AddTriangleFilled(at(0, r), at(135, r * .95f), at(225, r * .95f), c.C(color));
}
} // namespace

void Hud::Draw(const Canvas& stage, Box card, const std::vector<Page>& pages, const std::vector<const Row*>& keys) {
    clock += look.motion ? stage.ctx->dt : 0;
    stage.Fill(card, hex(0x2B2B2B), -14);
    const Clip c(stage.At(card.x, card.y), {0, 0, width, height});
    const Row &mark = At(pages, pScreen, 0, 0), &bound = At(pages, pScreen, 0, 1), &watchers = At(pages, pScreen, 0, 2), &events = At(pages, pScreen, 0, 3);
    const Row &notes = At(pages, pScreen, 1, 0), &warnings = At(pages, pScreen, 1, 1), &bomb = At(pages, pScreen, 1, 2), &radar = At(pages, pScreen, 1, 3), &arrows = At(pages, pScreen, 1, 4);
    const float k = windowScale / 1.1f, below = inset + 39.3f * k + 8;      // below the watermark
    Cross(c, At(pages, pView, 0, 0));
    Arrows(c, arrows);
    Warnings(c, warnings);
    Shown(c, "radar", radar.on, {width - inset, height - inset}, [&](const Canvas& p) { Radar(p, radar, (height - inset - below) / k - (watchers.on ? 91 : 0)); });
    Shown(c, "bomb", bomb.on, {middleX, height - inset}, [&](const Canvas& p) { Bomb(p, bomb); });
    Shown(c, "log", events.on, {inset, height - inset}, [&](const Canvas& p) { Log(p, events); });
    Shown(c, "notes", notes.on, {266, inset}, [&](const Canvas& p) { Notes(p, notes); });
    Shown(c, "watchers", watchers.on, {width - inset, below}, [&](const Canvas& p) { Watchers(p, watchers); });
    Shown(c, "keys", bound.on, {inset, inset}, [&](const Canvas& p) { Keys(p, bound, keys); });
    Shown(c, "mark", mark.on, {width - inset, inset}, [&](const Canvas& p) { Mark(p, mark); });
}

// two lines that end at the right, thin lines between their parts
void Hud::Mark(const Canvas& c, const Row& own) {
    constexpr float side = 8.1f, h = 39.3f, unitGap = 1.8f, gap = 5.5f;
    struct Part { enum Lead { None, Logo, Rate, Bars, Tick, Globe, Face } lead = None; std::string value; std::string_view unit; float tail = 0; };
    static constexpr float leadW[]{0, 7.4f + gap, 24.7f + 4, 8.4f + gap, 11.8f + 3.6f, 11.8f + 3.6f, 12.1f + gap};
    const bool delays = own.sub[0].on, machine = own.sub[1].on, person = own.sub[2].on;
    std::vector<Part> lines[2];
    lines[0] = {{Part::Logo, "Fluensia", ""}, {Part::None, "2.57", "K/D"}, {Part::None, Format("%.0f", double(Along(speed, clock))), "u/s"}};
    if (delays) {
        lines[0].push_back({Part::Rate, Format("%.0f", double(Along(frames, clock))), "fps"});
        lines[1] = {{Part::Bars, Format("%.0f", double(Along(ping, clock))), Word("мс")}, {Part::None, Format("%.1f", double(Along(spread, clock))), "var"}, {Part::None, "0%", "loss"}};
    }
    if (machine) lines[0].push_back({Part::None, "4.6", Word("ГГц")}), lines[0].push_back({Part::None, "2.1", Word("ГБ")});
    lines[1].push_back({Part::Tick, std::string(Word("Связь")), "", 1.3f}), lines[1].push_back({Part::Globe, "Valve EU", "", 2.5f});
    if (person) lines[1].push_back({Part::Face, userName, ""});
    const auto face = [](const Part& p) { return p.lead == Part::Logo ? fSign : p.unit.empty() ? fHint : fMeter; };
    const auto wide = [&](const Part& p) { return p.tail + leadW[p.lead] + c.Width(p.value, face(p)) + (p.unit.empty() ? 0 : unitGap + c.Width(p.unit, fMeter)); };
    float w = 0;
    for (const auto& l : lines) {
        float sum = 2 * side + 16.5f * float(l.size() - 1);
        for (const auto& p : l) sum += wide(p);
        w = std::max(w, sum);
    }
    w = c.Ease(c.Id("width"), w, 16);
    c.Fill({-w, 0, w, h}, hex(0x101010), -round);
    for (int n = 0; n < 2; n++) {
        const float y = n ? 30.1f : 9.9f;
        float x = -side;
        for (int i = int(lines[n].size()); i-- > 0;) {
            const Part& p = lines[n][size_t(i)];
            const float start = x - wide(p);
            float at = start;
            switch (p.lead) {
            case Part::Logo: c.Symbol(at + 3.7f, y, icon::logo, look.tone, icon::logo.w * .118f); break;
            case Part::Rate: {
                ImVec2 path[26];
                for (int k = 0; k < 26; k++) path[k] = c.P(at + 24.7f * float(k) / 25, y + Along(rate, clock - (25 - float(k)) / 25 * 5.6f + loop));
                c.dl->AddPolyline(path, 26, c.C(signal), 0, 1.1f * c.z);
                break;
            }
            case Part::Bars: for (int k = 0; k < 3; k++) c.Fill({at + 3.3f * float(k), y + 4.8f - 3.1f * float(k) - 2.6f, 2, 2.6f + 3.1f * float(k)}, Ink(1), .7f); break;
            case Part::Tick: c.Symbol(at + 5.9f, y, icon::checkCircle, signal, 16.4f); break;
            case Part::Globe: c.Symbol(at + 5.9f, y, icon::globe, signal, 16.4f); break;
            case Part::Face:
                if (const auto picture = Picture(Art::Avatar, 0)) c.Picture(picture, {at, y - 6.05f, 12.1f, 12.1f}, -3.5f);
                else c.Fill({at, y - 6.05f, 12.1f, 12.1f}, Ink(.6f), -3.5f);
                break;
            default: break;
            }
            at += leadW[p.lead];
            at += c.Text(at, y, p.value, Ink(1), face(p));
            if (!p.unit.empty()) c.Text(at + unitGap, y, p.unit, signal, fMeter);
            if (i) c.Fill({start - 8.75f, y - 5.5f, 1, 11}, alpha(look.tone, .4f));
            x = start - 16.5f;
        }
    }
}

void Hud::Keys(const Canvas& c, const Row& own, const std::vector<const Row*>& keys) {
    constexpr float w = 171.5f;
    const float t = clock - loop * std::floor(clock / loop);
    struct Line { const Row* row; float on; };
    std::vector<Line> lines;
    for (int i = 0; i < int(keys.size()) && lines.size() < 6; i++) {
        const float turn = t / loop * 3 + float(i) * .37f + .3f;            // somebody presses the keys now and then
        const float on = i == 0 ? Between(t, 2, 10.2f, .12f) : i == 1 ? 1 : Between(turn - std::floor(turn), 0, .2f, .02f);
        if (on > 0 || !own.sub[0].on) lines.push_back({keys[size_t(i)], on});
    }
    const float h = c.Ease(c.Id("height"), 27.9f + line * float(lines.size()), 18);
    Head(c, w, h, icon::keyboard, "Клавиши", int(lines.size()));
    const Clip in(c, {0, 0, w, h});
    for (int i = 0; i < int(lines.size()); i++) {
        const auto& l = lines[size_t(i)];
        const float y = 34.8f + line * float(i), cw = in.Width(l.row->bind.key, fKey) + 11;
        const Box chip{w - pad - cw, y - chipH / 2, cw, chipH};
        in.Text(pad, y, in.Fit(Word(l.row->label), 78, fHint), Ink(lerp(.6f, 1, l.on)), fHint);
        if (own.sub[1].on) in.Text(chip.x - 5.6f, y, Word(l.row->bind.mode == 1 ? "перекл." : "зажать"), Ink(.37f), fKey, 1);
        in.Fill(chip, mix(Ink(.08f), look.tone, l.on), -4.5f);
        in.Text(chip.Center().x, y, l.row->bind.key, mix(Ink(.6f), onAccent, l.on), fKey, .5f);
    }
}

void Hud::Watchers(const Canvas& stage, const Row& own) {
    constexpr float w = 142;
    static constexpr const char* names[]{"Mira", "kolya", "kirill"};
    const Canvas c = stage.At(-w, 0);
    Head(c, w, 27.9f + line * 3, icon::eye, "Наблюдатели", 3);
    for (int i = 0; i < 3; i++) {
        const float y = 34.8f + line * float(i), shown = c.Go(c.Id("faces"), own.sub[0].on ? 1.f : 0.f, motion::tab);
        c.Fade(shown).Disc(pad + 6, y, 6, mix(hex(0x55595C), look.tone, .25f + .3f * float(i)));
        c.Fade(shown).Text(pad + 6, y, std::string_view(names[i]).substr(0, 1), Ink(1), fTiny, .5f);
        c.Text(pad + 18 * shown, y, names[i], Ink(1), fHint);
        c.Text(w - pad, y, Word(i == 1 ? "свободно" : "от лица"), Ink(.37f), fKey, 1);
    }
}

// the newest line stands at the bottom, the others move up
void Hud::Log(const Canvas& c, const Row& own) {
    struct Event { std::string_view who, what; bool hit; };
    static constexpr Event events[]{{"kirill", "голова, -87", true}, {"kolya", "купил AWP", false}, {"Mira", "грудь, -32", true}, {"kirill", "руки, -14", true}, {"Mira", "купила броню", false}, {"kolya", "живот, -41", true}};
    constexpr float pitch = 18.5f, every = 2.5f;
    const float at = clock / every, since = (at - std::floor(at)) * every, in = ease::cssOut(unit(since / .25f));
    const int last = int(std::floor(at)), most = std::min(int(own.sub[0].value + .5f), int(150 / pitch));
    for (int i = 0; i <= most; i++) {
        const Event& e = events[size_t(((last - i) % 6 + 6) % 6)];
        const float y = -pitch * (float(i) + in) + pitch / 2;
        const Canvas k = c.Fade(i == 0 ? in : i == most ? 1 - in : 1);
        const std::string_view what = Word(e.what);
        const float name = k.Width(e.who, fKey);
        k.Fill({0, y - 8, name + k.Width(what, fKey) + 25, 16}, ground, -5);
        k.Disc(8, y, 2, e.hit ? signal : look.tone);
        k.Text(14, y, e.who, Ink(1), fKey);
        k.Text(18 + name, y, what, Ink(.6f), fKey);
    }
}

void Hud::Notes(const Canvas& c, const Row& own) {
    struct Note { const Shape* icon; std::string_view text; };
    static constexpr Note notes[]{{&icon::flag, "Раунд начался"}, {&icon::users3, "Осталось двое"}, {&icon::briefcase, "Время закупа"}};
    constexpr float every = 5, h = 26;
    const float at = clock / every, since = (at - std::floor(at)) * every, stay = std::min(own.sub[0].value, every);
    const Note& n = notes[int(at) % 3];
    const float in = ease::cssOut(unit(since / .25f)), out = stay < every ? unit((since - stay) / .2f) : 0;
    if (out >= 1) return;
    const std::string_view text = Word(n.text);
    const bool sound = own.sub[1].on;
    const float w = c.Width(text, fHint) + 38 + (sound ? 16 : 0);
    const Canvas k = c.Fade(in * (1 - out)).Moving(in < 1);
    const float y = h / 2 - 6 * (1 - in);
    k.Fill({-w / 2, y - h / 2, w, h}, ground, -round);
    k.Symbol(-w / 2 + 15, y, *n.icon, look.tone, 16);
    k.Text(-w / 2 + 27, y, text, Ink(1), fHint);
    if (sound) k.Symbol(w / 2 - 14, y, icon::sound, Ink(.6f), 15);
}

// what lands nearby: a ring that empties until it goes off
void Hud::Warnings(const Canvas& c, const Row& own) {
    struct Danger { float x, away, every, start; const Shape* icon; };
    static constexpr Danger dangers[]{{-118, 6, 3.6f, 0, &icon::alert}, {118, 4, 7, 2, &icon::flame}};
    for (int i = 0; i < 2; i++) {
        const Danger& d = dangers[i];
        const float t = c.Go(c.Id("danger", i), own.on && own.sub[size_t(i)].on ? 1.f : 0.f, motion::Pace{motion::pop.seconds, motion::pop.curve});
        if (t <= 0) continue;
        const float at = (clock + d.start) / d.every, left = 1 - (at - std::floor(at)), x = middleX + d.x, y = middleY;
        const Canvas k = c.Fade(t * std::min(1.f, 6 * left));
        k.Disc(x, y, 14, ground);
        k.Arc(x, y, 13, -90, -90 + 360 * left, signal, 1.8f);
        k.Symbol(x, y, *d.icon, Ink(1), 16);
        const auto gap = In(d.away);
        k.Text(x, y + 22.5f, Format("%d%s", gap.number, std::string(Word(gap.unit)).c_str()), Ink(.6f), fKey, .5f);
    }
}

void Hud::Bomb(const Canvas& c, const Row& own) {
    constexpr float w = 160, h = 39.3f, fuse = 40;
    const float left = fuse - (clock - fuse * std::floor(clock / fuse));
    c.Fill({-w / 2, -h, w, h}, ground, -round);
    c.Symbol(-w / 2 + 16, -h + 13.5f, icon::stopwatch, signal, 17);
    c.Text(-w / 2 + 29, -h + 13.5f, Word("Бомба на A"), Ink(1), fHint);
    c.Text(w / 2 - pad, -h + 13.5f, Format("%.1f", double(left)), left < 10 ? signal : Ink(1), fMeter, 1);
    const float hurt = c.Go(c.Id("hurt"), own.sub[0].on ? 34.f : 0.f, motion::tab);
    const Box bar{-w / 2 + pad, -11.5f, w - 2 * pad - hurt, 4};
    c.Fill(bar, Ink(.1f), 2);
    c.Fill({bar.x, bar.y, std::max(4.f, bar.w * left / fuse), 4}, signal, 2);
    c.Fade(hurt / 34).Text(w / 2 - pad, -9.5f, "-48", Ink(.6f), fKey, 1);
}

void Hud::Radar(const Canvas& stage, const Row& own, float most) {
    const float s = std::min(stage.Ease(stage.Id("size"), 1.05f * own.sub[0].value, 18), most), r = s / 2;
    const Canvas c = stage.At(-s, -s);
    c.Fill({0, 0, s, s}, ground, -round);
    c.Fill({pad, r - .5f, s - 2 * pad, 1}, Ink(.055f)), c.Fill({r - .5f, pad, 1, s - 2 * pad}, Ink(.055f));
    c.Ring(r, r, r * .5f, Ink(.055f), 1);
    const float turn = 24 * std::sin(clock / loop * 2 * pi), north = c.Go(c.Id("turns"), own.sub[1].on ? 1.f : 0.f, motion::tab);     // of the one who looks at it
    const auto place = [&](float angle, float away) {
        const float a = (angle - turn * north) * pi / 180, d = std::min(away / 42, 1.f) * (r - pad);
        return ImVec2{r + d * std::cos(a), r + d * std::sin(a)};
    };
    for (const auto& e : enemies) { const auto p = place(Along(e.angle, clock), Along(e.away, clock)); c.Disc(p.x, p.y, 2.6f, salmon); }
    for (const auto& [angle, away] : {std::pair{-118.f, 17.f}, std::pair{-52.f, 26.f}}) { const auto p = place(angle, away); c.Disc(p.x, p.y, 2.6f, look.tone); }
    Spot(c, r, r, 5.5f, -90 + turn * (1 - north), Ink(1));
}

// where the enemies are that are not on the screen; the farther the weaker
void Hud::Arrows(const Canvas& c, const Row& own) {
    const float t = c.Go(c.Id("arrows"), own.on ? 1.f : 0.f, motion::Pace{motion::pop.seconds, motion::pop.curve});
    if (t <= 0) return;
    const float radius = c.Ease(c.Id("radius"), own.sub[0].value * .77f, 18), words = c.Go(c.Id("words"), own.sub[1].on ? 1.f : 0.f, motion::tab);
    for (const auto& e : enemies) {
        const float angle = Along(e.angle, clock), away = Along(e.away, clock), a = angle * pi / 180;
        const float x = middleX + radius * std::cos(a), y = middleY + std::min(radius, 112.f) * std::sin(a);
        const Canvas k = c.Fade(t * std::clamp(1 - (away - 5) / 60, .3f, 1.f));
        const auto corner = [&](float turn) { const float b = a + turn * pi / 180; return k.P(x + 7.6f * std::cos(b), y + 7.6f * std::sin(b)); };
        const ImVec2 p[]{corner(0), corner(120), corner(240)};
        k.dl->AddConvexPolyFilled(p, 3, k.C(salmon));
        k.dl->AddPolyline(p, 3, k.C(alpha(salmon, .45f)), ImDrawFlags_Closed, 1.6f * k.z);
        const auto gap = In(away);
        c.Fade(t * words).Text(x, y + 15.7f, Format("%d%s", gap.number, std::string(Word(gap.unit)).c_str()), Ink(away < 9.5f ? 1 : .6f), fKey, .5f);
    }
}

// the sight of the page Вид
void Hud::Cross(const Canvas& c, const Row& own) {
    const float t = c.Go(c.Id("cross"), own.on ? 1.f : 0.f, motion::tab);
    if (t <= 0) return;
    const float length = .7f * own.sub[0].value, from = 1.55f * own.sub[1].value, thick = 2.8f;
    const Canvas k = c.Fade(t);
    const ImU32 color = own.paint.First();
    for (const float s : {-1.f, 1.f}) {
        k.Fill({middleX + (s < 0 ? -from - length : from), middleY - thick / 2, length, thick}, color);
        k.Fill({middleX - thick / 2, middleY + (s < 0 ? -from - length : from), thick, length}, color);
    }
    if (own.sub[2].on) k.Fill(Box::Around({middleX, middleY}, thick, thick), color);
}
} // namespace fluensia
