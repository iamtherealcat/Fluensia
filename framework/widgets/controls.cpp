#include "../headers/controls.hpp"
#include "../settings/motion.hpp"
#include "../settings/words.hpp"
#include "../headers/pane.hpp"
#include "../headers/icons.hpp"
#include <bit>

namespace fluensia {
namespace {
constexpr float cell = 3;                           // of the squares in a switch

int Squares(const Canvas& c) { return c.ctx->gpu ? c.ctx->gpu->Shader("squares") : -1; }

bool Tight(const std::string& unit) { return unit.empty() || unit == "%" || unit == "\xc2\xb0"; }     // stands directly behind the number
std::string Number(float v, int digits) { return Format("%.*f", digits, double(std::abs(v) < 1e-4f ? 0 : v)); }
std::string Chosen(const Row& r) {
    if (!r.text.empty()) return std::string(Word(r.text));
    if (!r.several) return size_t(r.choice) < r.options.size() ? std::string(Word(r.options[size_t(r.choice)])) : std::string();
    const int n = std::popcount(r.many);
    if (!n) return std::string(Word("Нет"));
    if (n > 2) return Format("%d %s", n, std::string(Word("выбрано")).c_str());
    std::string t;
    for (size_t i = 0; i < r.options.size(); i++) if (r.many >> i & 1) t += (t.empty() ? "" : ", ") + std::string(Word(r.options[i]));
    return t;
}

// The squares of a switch grow column by column, from the left; parts of a cell, a line for every frame of the recording.
constexpr int columns = 12, lines = 6;
constexpr float growing[][columns]{
    {}, {.04f, .06f}, {.3f, .34f, .2f, .09f, .08f, .1f, .1f, .08f}, {.3f, .37f, .31f, .29f, .29f, .3f, .14f, .1f, .06f},
    {.3f, .4f, .42f, .39f, .33f, .37f, .35f, .28f, .14f, .12f}, {.3f, .4f, .57f, .67f, .5f, .44f, .4f, .37f, .34f, .36f, .36f, .3f},
    {.3f, .4f, .65f, 1, .86f, .79f, .6f, .44f, .39f, .39f, .36f, .38f}, {.3f, .4f, .65f, 1, 1, 1, .95f, .77f, .63f, .57f, .53f, .42f},
    {.3f, .4f, .65f, 1, 1, 1, 1, 1, .98f, .9f, .78f, .55f}, {.3f, .4f, .65f, 1, 1, 1, 1, 1, 1, 1, .98f, .77f}, {.3f, .4f, .65f, 1, 1, 1, 1, 1, 1, 1, 1, 1}};
constexpr float going[][columns]{
    {.3f, .4f, .65f, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {.3f, .4f, .65f, 1, 1, 1, 1, 1, 1, .95f, .92f, .7f}, {.3f, .4f, .63f, .98f, .98f, .98f, .95f, .64f, .51f, .46f, .53f, .41f},
    {.3f, .39f, .63f, .96f, .71f, .57f, .51f, .38f, .34f, .31f, .4f, .4f}, {.3f, .4f, .48f, .56f, .43f, .4f, .4f, .35f, .2f, .15f, .2f, .15f},
    {.3f, .39f, .31f, .33f, .33f, .35f, .34f}, {.3f, .38f, .32f, .31f, .25f, .18f, .1f}, {.3f, .33f, .02f, .18f, .06f, .14f, .05f}, {.25f, .23f, .03f, .03f}, {.05f, .16f}, {}};
// some squares grow a little before or after the others of their column, in frames
struct Uneven { int line, column; float frames; };
constexpr Uneven early[]{{3, 3, .6f}, {5, 3, .6f}, {0, 4, .5f}, {5, 4, -.4f}, {3, 2, .3f}, {5, 2, .3f}, {0, 2, -.3f}};

void Toggled(const Canvas& c, ImGuiID id, float right, float y, bool on) {
    constexpr float w = 34, h = 18, knob = 12, gap = 3;
    const Box b{right - w, y - h / 2, w, h};
    c.Fill(b, Ink(.08f), -6);
    const float t = c.Go(sub(id, 10), on ? 1.f : 0.f, Way{look.motion ? float((on ? std::size(growing) : std::size(going)) - 1) / 60 : 0, {0, 0, 1, 1}});
    if (t > 0) {
        const float last = float((on ? std::size(growing) : std::size(going)) - 1), at = on ? t * last : std::max(0.f, (1 - t) * last - .5f);
        const auto size = [&](int column, float frame) {
            const int k = std::clamp(int(frame), 0, int(last) - 1);
            const auto* table = on ? growing : going;
            return lerp(table[k][column], table[k + 1][column], std::clamp(frame - float(k), 0.f, 1.f));
        };
        Quad q = c.Make(b, -6, Squares(c));
        q.Set(0, look.tone).Set(1, cell * c.z, columns, lines, -c.z).Set(2, 1.f);
        for (int i = 0; i < columns * lines; i++) q.p[12 + i] = size(i % columns, at);
        for (const auto& u : early) if (at < last) q.p[12 + u.line * columns + u.column] = size(u.column, at + u.frames);
        c.Effect(q);
    }
    // the front end of the knob runs ahead, the other one follows
    const float left = c.Go(sub(id, 11), on ? w - gap - knob : gap, on ? motion::trail : motion::lead);
    const float end = c.Go(sub(id, 12), on ? w - gap : gap + knob, on ? motion::lead : motion::trail);
    c.Fill({b.x + left, y - knob / 2, end - left, knob}, mix(Ink(.55f), onAccent, c.Go(sub(id, 13), on ? 1.f : 0.f, motion::knob)), -3);
}
void Checked(const Canvas& c, ImGuiID id, float right, float y, bool on) {
    constexpr float w = switchW[1];
    constexpr int n = 6;
    const Box b{right - w, y - w / 2, w, w};
    c.Fill(b, Ink(.095f), -7);
    const float t = c.Tween(sub(id, 20), on, look.motion ? motion::ticking : 0);
    if (t <= 0) return;
    // a wave of growing squares from the left to the right, a little uneven; going off the right side leaves first
    static constexpr float uneven[n * n]{0, .1f, .01f, 0, -.02f, 0, -.06f, .09f, .04f, 0, -.03f, .03f, -.06f, -.03f, 0, 0, 0, .04f,
                                         -.04f, 0, 0, 0, .05f, .06f, -.04f, .08f, 0, 0, -.09f, -.12f, .05f, -.04f, .06f, 0, .03f, -.05f};
    const float a = 1.6f * t;
    Quad q = c.Make(b, -7, Squares(c));
    q.Set(0, look.tone).Set(1, w / n * c.z, n, n).Set(2, 1.f);
    for (int i = 0; i < n * n; i++) {
        const float s = a - .11f * float(i % n) + uneven[i];
        q.p[12 + i] = s < .22f ? 0 : s > .85f ? 1 : s;
    }
    c.Effect(q);
    const float mark = on ? unit(t * 11 / 4) : unit((t * 11 - 5) / 3);
    c.Fade(mark).Moving(mark < 1).Symbol(b.Center().x, y, icon::tick, onAccent, 20 * lerp(.4f, 1, mark));
}
// a round spot of squares that opens from its middle
void Dotted(const Canvas& c, ImGuiID id, float right, float y, bool on) {
    constexpr int n = 5;
    constexpr float w = switchW[2], pitch = 3;
    const float x = right - w / 2, t = c.Go(sub(id, 30), on ? 1.f : 0.f, motion::knob);
    c.Disc(x, y, w / 2, Ink(.08f));
    Quad q = c.Make(Box::Around({x, y}, n * pitch, n * pitch), n * pitch / 2 + .4f, Squares(c));
    q.Set(0, mix(Ink(.55f), look.tone, t)).Set(1, pitch * c.z, n, n).Set(2, 1.f);
    for (int i = 0; i < n * n; i++) {
        const float away = std::hypot(float(i % n - n / 2), float(i / n - n / 2));
        q.p[12 + i] = std::max(away < .5f ? .8f : away < 1.2f ? .5f : 0.f, unit(t * 2.2f - away * .42f));
    }
    c.Effect(q);
}
} // namespace

Give::Give(const Canvas& c, ImGuiID id, Box b, float size) : Arrival(c, b, {1, 0, lerp(1, size, c.Go(sub(id, 97), Held(c, id) ? 1.f : 0.f, motion::press)), {}}) {}
std::string ValueText(const Row& r) { return Number(r.value, r.digits) + (Tight(r.unit) ? "" : " ") + r.unit; }

void PaintFill(const Canvas& c, Box b, const Paint& paint, float r) {
    const int shader = c.ctx->gpu ? c.ctx->gpu->Shader("picker") : -1;
    if (!paint.linear || shader < 0) return c.Fill(b, paint.First(), r);
    const int n = std::min(int(paint.stops.size()), 8);
    Quad q = c.Make(b, r, shader);
    q.Set(1, 3.f, 0, float(n));
    for (int i = 0; i < n; i++) q.Set(2 + i, paint.stops[size_t(i)].color.Pack()), q.p[40 + i] = paint.stops[size_t(i)].at;
    c.Effect(q);
}

static ImGuiID DesignId(int i) { return ImHashStr("design of the switches", 0, ImGuiID(i)); }
void StepDesign(const Canvas& c) {
    for (int i = 0; i < 3; i++) c.Go(DesignId(i), int(design) == i ? 1.f : 0.f, motion::design);
}
float Switch(const Canvas& c, ImGuiID id, float right, float y, bool& on) {
    const float w = switchW[int(design)];
    const Box hit{right - w - 4, y - 16, w + 8, 32};
    if (c.Click(id, hit)) on = !on;
    static constexpr decltype(&Toggled) looks[]{Toggled, Checked, Dotted};
    for (int i = 0; i < 3; i++) {
        const float shown = c.Seen(DesignId(i), int(design) == i ? 1.f : 0.f);
        if (shown > 0) looks[i](c.Fade(shown), id, right, y, on);
    }
    return w;
}

float Slider(const Canvas& c, ImGuiID id, float right, float y, Row& r, int count) {
    constexpr float pitch = 4, knobW = 10, knobH = 16;
    const float w = pitch * float(count);
    const Box b{right - w, y - 12, w, 24};
    const float from = b.x + knobW / 2, span = w - knobW, range = std::max(1e-6f, r.max - r.min);
    const auto snap = [&](float t) { return std::clamp(r.min + std::round(t * range / r.step) * r.step, r.min, r.max); };
    const bool held = c.Drag(id, b.Grow(4, 2));
    const float hand = unit((c.Mouse().x - from) / span);
    if (held) r.value = snap(hand);
    float at = unit((r.value - r.min) / range);
    const ImGuiID place = sub(id, 1), start = sub(id, 4);
    const float taken = c.Go(sub(id, 5), held ? 1.f : 0.f, held ? Way(motion::take) : Way{});
    if (held && taken <= 0) c.Set(start, c.Get(place, at));
    if (held || !look.motion) c.Set(place, at = held ? hand : at);
    else at = c.Ease(place, at, motion::glide);
    const float x = from + span * at, thumb = held ? from + span * lerp(c.Get(start, at), at, taken) : x;      // the thumb comes to the pointer
    // a light runs through the filled squares, slower the more there are of them; every slider begins somewhere else
    constexpr float width = 4.6f, wave = 22.4f;
    const float past = c.Get(sub(id, 2), float(id % 997) / 997) + (look.motion ? c.ctx->dt / (1.17f * std::pow(2.83f, at)) : 0);
    c.Set(sub(id, 2), past - std::floor(past));
    Quad q = c.Make({b.x, y - pitch, w, 2 * pitch}, 0, Squares(c));
    q.Set(0, white).Set(1, pitch * c.z, float(count), 2).Set(2, 2.f, 3 / pitch, (x - b.x) * c.z, past * wave).Set(3, .125f, .68f, .27f).Set(4, width, wave);
    c.Effect(q);
    const float grown = 1 + .1f * (look.motion ? c.Ease(sub(id, 3), held ? 1.f : 0.f, motion::grip) : 0);
    c.Fill(Box::Around({thumb, y}, knobW * grown, knobH * grown), look.tone, -4 * grown);
    float left = b.x - 8;
    if (!r.unit.empty()) left -= c.Text(left, y, Word(r.unit), Ink(1), fValue, 1) + (Tight(r.unit) ? 0 : 1.3f);
    left -= .7f + c.Text(left - .7f, y, Number(r.value, r.digits), Ink(1), fValue, 1);
    return right - left;
}

void PopupBox(const Canvas& c, float w, float h) {
    c.Shadow({0, 0, w, h}, -12, 14, hex(0x000000, .35f), {0, 6});
    c.Fill({0, 0, w, h}, popupFill, -12);
}
Popup& OpenUnder(const Canvas& c, ImGuiID id, Box b, float w, float h, std::function<void(Canvas&, Popup&)> draw, const Way& in) {
    constexpr float gap = 6;
    const Bezier curve = in.curve;
    auto& p = c.Open(id, {b.Right() - w, b.Bottom() + gap, w, h}, [=](Canvas& k, Popup& me) {
        // it goes evenly, from where it was when it closes before it was open
        const ImGuiID last = k.Id("shown");
        if (me.open && me.t > 0) k.Set(last, curve(me.t) / me.t);
        const float e = std::min(1.f, me.t * k.Get(last, 1));
        const bool still = e >= 1;
        if (!still) k.Begin();
        PopupBox(k, w, h);
        draw(k, me);
        if (!still) k.End({.box = {-40, -40, w + 80, h + 90}, .opacity = e, .scale = me.open ? lerp(.96f, 1, e) : 1, .pivot = {w, me.foot > 0 ? h : 0}});
    }, 2 * gap + b.h);
    const float above = c.P(0, b.y - gap).y;
    if (room.h > 0 && p.foot == 0 && p.pos.y + h * c.z > room.Bottom() && above - h * c.z > room.y) p.foot = above, p.pos.y = above - h * c.z;
    p.in = look.motion ? in.seconds : 0, p.out = look.motion ? motion::popOut : 0;
    return p;
}
Popup& OpenUnder(const Canvas& c, ImGuiID id, Box b, float w, float h, std::function<void(Canvas&, Popup&)> draw) { return OpenUnder(c, id, b, w, h, std::move(draw), motion::pop); }

void OpenList(const Canvas& c, ImGuiID id, Box b, float w, const std::vector<std::string>& options, std::function<bool(int)> chosen, std::function<void(int)> pick, bool filled, bool stays) {
    const float gap = filled ? 2.f : 0.f, line = 30;
    OpenUnder(c, id, b, w, (line + gap) * float(options.size()) - gap + 2 * optionPad, [=](Canvas& p, Popup&) {
        for (int i = 0; i < int(options.size()); i++) {
            const Box l{optionPad, optionPad + (line + gap) * float(i), w - 2 * optionPad, line};
            const Box hit = l.Grow(0, gap / 2);
            const bool on = chosen(i);
            const float over = p.Go(p.Id("over", i), p.Hot(hit) ? 1.f : 0.f, motion::hover), lit = p.Go(p.Id("on", i), on ? 1.f : 0.f, motion::flip);
            p.Fill(l, Ink(.05f * std::max(over, filled ? lit : 0.f)), -8);
            p.Text(filled ? 12.f : 29.8f, l.Center().y, Word(options[size_t(i)]), Ink(lerp(.6f, 1, std::max(over, lit))), fRow);
            p.Fade(lit).Symbol(filled ? w - 17 : 15.f, l.Center().y, icon::check, Ink(1), 20);
            if (!p.Click(p.Id("pick", i), hit)) continue;
            pick(i);
            if (!stays) p.ctx->Close(p.seed);
        }
    });
}
static void OpenOptions(const Canvas& c, ImGuiID id, Box b, float w, Row& r, bool filled) {
    Row* row = &r;
    OpenList(c, id, b, w, r.options, [row](int i) { return row->several ? (row->many >> i & 1) != 0 : row->choice == i; },
             [row](int i) { if (row->several) row->many ^= 1u << i; else row->choice = i; }, filled, r.several);
}
void OpenLink(const Canvas& c, ImGuiID id, float right, float y, Row& r) {
    const Box b{right - 24, y - 12, 24, 24};
    if (r.open) r.open(c, sub(id, 9), b);
    else if (!r.options.empty()) OpenOptions(c, sub(id, 9), b, linkW, r, false);
}
float LinkValue(const Canvas& c, ImGuiID id, float right, float y, Row& r, bool lit) {
    const std::string text = Chosen(r);
    const float w = c.Width(text, fRow) + 18;
    const bool open = c.IsOpen(sub(id, 9));
    const float over = c.Go(sub(id, 1), lit || open ? 1.f : 0.f, motion::hover), t = c.Go(sub(id, 2), open && !r.open ? 1.f : 0.f, motion::turn);
    c.Text(right - 18, y, text, Ink(lerp(.6f, 1, over)), fRow, 1);
    c.Moving(t > 0 && t < 1).Symbol(right - 5.5f, y, icon::chevronRight, Ink(lerp(.6f, 1, over)), 20, 1, 90 * t);
    return w;
}
float SelectBox(const Canvas& c, ImGuiID id, float right, float y, Row& r, float w) {
    const Box b{right - w, y - 14, w, 28};
    const bool open = c.IsOpen(sub(id, 9));
    if (c.Click(id, b)) OpenOptions(c, sub(id, 9), b, w, r, true);
    const float lit = c.Go(sub(id, 1), open ? .05f : c.Hot(b) && !Held(c, id) ? .01f : 0.f, motion::hover), t = c.Go(sub(id, 2), open ? 1.f : 0.f, motion::turn);
    const Give k(c, id, b, .9875f);
    k.Fill(b, Ink(.08f + lit), -8);
    k.Text(b.x + 12, y, k.Fit(Chosen(r), w - 42, fRow), Ink(1), fRow);
    k.Moving(t > 0 && t < 1).Symbol(right - 19, y, icon::chevronDown, Ink(.6f), 20, 1, 180 * t);
    return w;
}
namespace {
// segments of the same width; the mark slides to the chosen one
template <class Show> float Bar(const Canvas& c, ImGuiID id, float right, float y, int n, int& choice, float w, Show show) {
    constexpr float h = 28, pad = 2, gap = 2;
    const float total = float(n) * w + float(n - 1) * gap + 2 * pad;
    const auto box = [&](int i) { return Box{right - total + pad + (w + gap) * float(i), y - h / 2 + pad, w, h - 2 * pad}; };
    for (int i = 0; i < n; i++) if (c.Click(sub(id, 10 + i), box(i).Grow(gap / 2, pad))) choice = i;
    c.Fill({right - total, y - h / 2, total, h}, Ink(.07f), -8);
    if (choice >= 0 && choice < n) {
        const ImGuiID last = sub(id, 2), flip = sub(id, 3);
        if (c.Get(last, float(choice)) != float(choice)) c.Set(flip, 1 - c.Get(flip));
        c.Set(last, float(choice));
        const float q = c.Go(sub(id, 4), c.Get(flip), motion::swap);
        c.Fade(1 - q * (1 - q)).Fill(box(0).Move((w + gap) * motion::Swung(c, sub(id, 1), float(choice), motion::segment), 0), look.tone, -7);
    }
    for (int i = 0; i < n; i++) {
        const bool held = Held(c, sub(id, 10 + i));
        const float on = c.Go(sub(id, 70 + i), i == choice ? 1.f : 0.f, motion::dim), ink = c.Go(sub(id, 40 + i), held ? .53f : .66f, held ? Way{} : motion::flip);
        show(i, box(i).Center(), mix(Ink(ink), onAccent, on));
    }
    return total;
}
} // namespace
float SegmentBar(const Canvas& c, ImGuiID id, float right, float y, const std::vector<std::string>& words, int& choice, float total) {
    const int n = int(words.size());
    float w = (total - 4 - 2 * float(n - 1)) / float(n);
    if (total <= 0) {
        w = 0;
        for (const auto& t : words) w = std::max(w, c.Width(Word(t), fGroup) + 23);
    }
    return Bar(c, id, right, y, n, choice, w, [&](int i, ImVec2 at, ImU32 color) { c.Text(at.x, at.y, Word(words[size_t(i)]), color, fGroup, .5f); });
}
float SegmentBar(const Canvas& c, ImGuiID id, float right, float y, const std::vector<const Shape*>& icons, int& choice) {
    return Bar(c, id, right, y, int(icons.size()), choice, 28, [&](int i, ImVec2 at, ImU32 color) { c.Symbol(at.x, at.y, *icons[size_t(i)], color, 20); });
}

bool PushButton(const Canvas& c, ImGuiID id, Box b, std::string_view text, Tint tint, const Shape* shape) {
    const bool click = c.Click(id, b);
    const float over = c.Go(sub(id, 1), c.Hot(b) && !Held(c, id) ? 1.f : 0.f, motion::hover);
    const Give k(c, id, b);
    const ImU32 ink = tint == Tint::Accent ? onAccent : Ink(tint == Tint::Quiet ? lerp(.6f, 1, over) : 1);
    k.Fill(b, tint == Tint::Accent ? mix(look.tone, look.Lit(), over) : Ink((tint == Tint::Plate ? .09f : 0) + .035f * over), -8);
    text = Word(text);
    const float w = c.Width(text, fPush) + (shape ? 24 : 0);
    if (shape) k.Symbol(b.Center().x - w / 2 + 9, b.Center().y, *shape, ink, 20);
    k.Text(b.Center().x + w / 2, b.Center().y, text, ink, fPush, 1);
    return click;
}
bool IconButton(const Canvas& c, ImGuiID id, float x, float y, const Shape& shape, float ink, float size, float box, float plate) {
    const Box b = Box::Around({x, y}, box, box);
    const bool click = c.Click(id, b);
    const float over = c.Go(sub(id, 1), c.Hot(b) ? 1.f : 0.f, motion::hover);
    const Give k(c, id, b);
    k.Fill(b, Ink(lerp(plate, std::max(.08f, plate + .035f), over)), -7);
    k.Symbol(x, y, shape, Ink(lerp(ink, 1, over)), size);
    return click;
}
bool SwatchBox(const Canvas& c, ImGuiID id, float x, float y, const Paint& paint, float shown) {
    const Box b = Box::Around({x, y}, 16, 16);
    const float over = c.Go(sub(id, 1), c.Hot(b.Grow(4)) && !Held(c, id) ? 1.f : 0.f, motion::hover);
    PaintFill(c.Fade(shown), b.Grow(over), paint, -4.6f - over);
    return c.Click(id, b.Grow(4));
}
void CardBox(const Canvas& c, Box b) { CardPane(c, b, -14); }
void GroupTitle(const Canvas& c, float x, float y, std::string_view text) { c.Text(x, y, Word(text), Ink(.67f), fGroup); }
void Divider(const Canvas& c, float x, float y, float w) { c.Fill({x, y - .4f, w, .8f}, Ink(.06f)); }

void Tooltip(const Canvas& c, ImGuiID id, Box row, std::string_view text, bool over) {
    const ImGuiID wait = sub(id, 51);
    const bool busy = std::any_of(c.ctx->popups.begin(), c.ctx->popups.end(), [](const Popup& p) { return p.open; });    // not beside a small window
    c.Set(wait, over && !busy ? c.Get(wait) + c.ctx->dt : 0);
    const float t = c.Go(sub(id, 50), c.Get(wait) > motion::hintWait ? 1.f : 0.f, motion::hint);
    if (t <= 0) return;
    text = Word(text);
    const Box b{row.x + 4, row.Center().y - 35 - 13, c.Width(text, fHint) + 20, 26};
    const Canvas k = c.Fade(t);
    k.Shadow(b, -8, 8.5f, hex(0x000000, .2f), {0, 5});
    k.Fill(b, popupFill, -8);
    k.Text(b.x + 10, b.Center().y, text, Ink(1), fHint);
}

namespace {
// the name of the key or mouse button that went down in this frame
const char* Pressed() {
    static constexpr const char* mouse[]{nullptr, "M2", "M3", "M4", "M5"};
    for (int i = 1; i < 5; i++) if (ImGui::IsMouseClicked(i)) return mouse[i];
    for (int k = ImGuiKey_NamedKey_BEGIN; k < ImGuiKey_MouseLeft; k++) {
        const auto key = ImGuiKey(k);
        if (key >= ImGuiKey_GamepadStart && key <= ImGuiKey_GamepadRStickDown) continue;
        if (!ImGui::IsKeyPressed(key, false)) continue;
        switch (key) {
        case ImGuiKey_LeftShift: case ImGuiKey_RightShift: return "Shift";
        case ImGuiKey_LeftCtrl: case ImGuiKey_RightCtrl: return "Ctrl";
        case ImGuiKey_LeftAlt: case ImGuiKey_RightAlt: return "Alt";
        default: return ImGui::GetKeyName(key);
        }
    }
    return nullptr;
}
} // namespace
void OpenBind(const Canvas& c, ImGuiID id, Box b, Bind& bind) {
    constexpr float w = 231, line = 30, top = 5.5f;
    Bind* q = &bind;
    OpenUnder(c, id, b, w, 2 * line + 2 * top, [q](Canvas& p, Popup& me) {
        const ImGuiID wait = p.Id("wait");
        const float y = top + line / 2, second = y + line;
        const bool waiting = p.Get(wait) > 0;
        p.Text(9.5f, y, Word("Клавиша"), Ink(1), fRow);
        const std::string shown(waiting ? Word("нажмите...") : q->key.empty() ? Word("Нет") : std::string_view(q->key));
        const float kw = std::max(34.f, p.Width(shown, fRow) + 20);
        const Box field{w - 9.5f - kw, y - 12, kw, 24};
        if (waiting) {
            me.keep = true;
            if (const char* key = me.age > .1f ? Pressed() : nullptr) {
                const std::string_view name = key;
                if (name == "Backspace" || name == "Delete") q->key.clear(), q->listed = false;
                else if (name != "Escape") q->key = key, q->listed = true;
                p.Set(wait, 0), p.ctx->taken = true;
            }
        } else me.keep = false;
        const float over = p.Go(p.Id("over"), p.Hot(field) || waiting ? 1.f : 0.f, motion::hover), lit = p.Go(p.Id("lit"), waiting ? 1.f : 0.f, motion::flip);
        p.Fill(field, mix(Ink(.08f + .035f * over), look.tone, lit), -7);
        p.Text(field.Center().x, y, shown, mix(Ink(1), onAccent, lit), fRow, .5f);
        if (p.Click(p.Id("field"), field)) p.Set(wait, waiting ? 0.f : 1.f), me.age = 0;
        else if (waiting && ImGui::IsMouseClicked(0)) p.Set(wait, 0);
        p.Text(9.5f, second, Word("Режим"), Ink(1), fRow);
        static const std::vector<std::string> modes{"зажать", "перекл."};
        SegmentBar(p, p.Id("mode"), w - 9.5f, second, modes, q->mode, 150);
    });
}
} // namespace fluensia
