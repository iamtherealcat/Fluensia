#include "../headers/picker.hpp"
#include "../settings/motion.hpp"
#include "../settings/words.hpp"
#include "../headers/controls.hpp"
#include "../headers/icons.hpp"
#include <map>

namespace fluensia {
namespace {
constexpr float w = 231, h = 296, pad = 9.5f, inner = w - 2 * pad, thumb = 7;      // thumb: radius of the rings; at the ends they stand inside
constexpr int most = 8;                             // stops of a gradient
// kept colours, the same in every picker
std::vector<ImU32> kept{hex(0xFF0066), hex(0xEEEEEE), hex(0x6F9CFF), hex(0xA58BFF), hex(0xFF89B7), hex(0xFFA05E), hex(0xFACD51)};
const std::vector<std::string> formats{"HEX", "RGB", "HSB"};

struct Edit {
    float hue = 0, s = 0, v = 0;                    // hue and saturation stay when the colour is black or grey
    int stop = 0, format = 0;
    bool fresh = true;
    ImU32 before = white;
    std::string text, share;
};

void Ring(const Canvas& c, float x, float y, ImU32 color) {
    c.Shadow(Box::Around({x, y}, 2 * thumb, 2 * thumb), thumb, 1.5f, hex(0x000000, .35f), {0, .5f});
    c.Disc(x, y, thumb, white);
    c.Disc(x, y, thumb - 2.2f, color);
}
void Field(const Canvas& c, Box b, float r, int kind, ImU32 color) {
    Quad q = c.Make(b, r, c.ctx->gpu ? c.ctx->gpu->Shader("picker") : -1);
    q.Set(0, color).Set(1, float(kind), 4 * c.z);
    c.Effect(q);
}
float Place(const Box& b, float t) { return lerp(b.x + thumb, b.Right() - thumb, t); }
float Along(const Canvas& c, const Box& b) { return unit((c.Mouse().x - b.x - thumb) / (b.w - 2 * thumb)); }

bool Same(ImU32 a, ImU32 b) { return ((a ^ b) & 0xffffff) == 0; }
std::string Write(const Edit& e, const Color& c) {
    if (e.format == 0) return Format("#%06X", c.Rgb24());
    if (e.format == 1) return Format("%d, %d, %d", int(c.r * 255 + .5f), int(c.g * 255 + .5f), int(c.b * 255 + .5f));
    return Format("%.0f, %.0f, %.0f", double(e.hue * 360), double(e.s * 100), double(e.v * 100));
}
bool Read(const Edit& e, Color& c) {
    if (e.format == 0) {
        const auto from = e.text.find_first_not_of("# ");
        if (from == std::string::npos || e.text.size() - from != 6) return false;
        c = Color::From(hex(unsigned(std::strtoul(e.text.c_str() + from, nullptr, 16))));
        return true;
    }
    float v[3]{};
    const char* at = e.text.c_str();
    for (float& x : v) {
        char* end = nullptr;
        x = std::strtof(at, &end);
        if (end == at) return false;
        for (at = end; *at == ',' || *at == ' ';) at++;
    }
    c = e.format == 1 ? Color{unit(v[0] / 255), unit(v[1] / 255), unit(v[2] / 255), 1} : Color::Hsv(unit(v[0] / 360), unit(v[1] / 100), unit(v[2] / 100));
    return true;
}
Color Between(const Paint& p, float t) {
    const Stop *a = nullptr, *b = nullptr;
    for (const auto& s : p.stops) {
        if (s.at <= t && (!a || s.at >= a->at)) a = &s;
        if (s.at >= t && (!b || s.at < b->at)) b = &s;
    }
    if (!a || !b) return (a ? a : b)->color;
    return perceptual(a->color, b->color, ramp(a->at, b->at, t));
}

// the row of a gradient: a chip for every stop, the gradient itself, less and more
void Stops(const Canvas& c, Paint& q, Edit& e, bool& changed) {
    constexpr float y = 52, size = 20, pitch = 24.1f;
    const int n = int(q.stops.size());
    const float step = n < 3 ? pitch : (103 - size) / float(n - 1);         // more stops overlap
    for (int i = n; i-- > 0;) {
        const Box b{pad + step * float(i), y - size / 2, size, size};
        const float on = c.Go(c.Id("chip", i), e.stop == i ? 1.f : 0.f, motion::hover);
        c.Fill(b, mix(popupFill, white, on), -5.5f);
        c.Fill(b.Grow(-1.8f * on), q.stops[size_t(i)].color.Opaque(), -5.5f + 1.2f * on);
        if (c.Press(b)) e.stop = i, e.fresh = true;
    }
    const float left = pad + step * float(n - 1) + size + 8;
    const Box bar{left, y - size / 2, 173.7f - left, size};
    Paint shown = q;
    shown.linear = true;
    PaintFill(c, bar, shown, -5.5f);
    if (c.Drag(c.Id("place"), bar)) q.stops[size_t(e.stop)].at = unit((c.Mouse().x - bar.x) / bar.w), changed = true;
    const bool many = n > 2, free = n < most;
    if (IconButton(c.Fade(many ? 1 : .35f).Dead(!many), c.Id("less"), 187.6f, y, icon::minus))
        q.stops.erase(q.stops.begin() + e.stop), e.stop = std::max(0, e.stop - 1), e.fresh = changed = true;
    if (IconButton(c.Fade(free ? 1 : .35f).Dead(!free), c.Id("more"), 211.7f, y, icon::plus)) {
        // into the middle of the widest gap, in the colour that is there
        std::vector<float> places{0, 1};
        for (const auto& s : q.stops) places.push_back(s.at);
        std::sort(places.begin(), places.end());
        float wide = -1, to = .5f;
        for (size_t i = 1; i < places.size(); i++) if (places[i] - places[i - 1] > wide) wide = places[i] - places[i - 1], to = (places[i] + places[i - 1]) / 2;
        const Color color = Between(q, to);
        q.stops.push_back({to, color}), e.stop = int(q.stops.size()) - 1, e.fresh = changed = true;
    }
}
} // namespace

void OpenPicker(const Canvas& c, ImGuiID id, Box b, Paint& paint, std::function<void()> changed) {
    static std::map<ImGuiID, Edit> edits;
    Edit* e = &(edits[id] = {});
    Paint* q = &paint;
    if (q->stops.empty()) *q = Paint::Of(white);
    if (q->stops.size() < 2) q->stops.push_back({1, q->stops[0].color});
    e->before = q->First();
    OpenUnder(c, id, b, w, h, [q, e, changed](Canvas& p, Popup&) {
        e->stop = std::clamp(e->stop, 0, int(q->stops.size()) - 1);
        // the list of the stops changes in this function, so the colour is looked up each time
        const auto now = [q, e]() -> Color& { return q->stops[std::min(q->stops.size() - 1, size_t(q->linear ? e->stop : 0))].color; };
        if (e->fresh) {
            const float hue = e->hue, s = e->s;
            now().ToHsv(e->hue, e->s, e->v), e->fresh = false;
            if (e->v <= 0) e->s = s;
            if (e->s <= 0 || e->v <= 0) e->hue = hue;
        }
        bool hit = false;
        const auto put = [&] {
            const float a = now().a;
            now() = Color::Hsv(e->hue, e->s, e->v);
            now().a = a, hit = true;
        };
        // one colour or a gradient; the chosen tab has the colour that is edited
        static constexpr const char* names[]{"Цвет", "Градиент"};
        float x = pad;
        for (int i = 0; i < 2; i++) {
            const Box tab{x, 10, p.Width(Word(names[i]), fPop) + 20, 24};
            const bool on = int(q->linear) == i;
            const float t = p.Go(p.Id("tab", i), on ? 1.f : 0.f, on ? Way{0, ease::cssOut} : Way(motion::enter)), over = p.Go(p.Id("tab over", i), p.Hot(tab) ? 1.f : 0.f, motion::hover);
            p.Fill(tab, mix(Ink(.06f + .035f * over), q->linear ? hex(0xEEEEEE) : now().Opaque(), t), -7);
            p.Text(tab.Center().x, tab.Center().y, Word(names[i]), mix(Ink(lerp(.6f, 1, over)), onAccent, t), fPop, .5f);
            if (p.Click(p.Id("choose", i), tab) && !on) {
                const bool same = q->stops[0].color.Pack() == q->stops[1].color.Pack() || q->stops[1].color.Opaque() == (e->before | 0xff000000);     // no second colour chosen yet
                if (i == 1 && same) q->stops[1].color = Color::From(hex(0xE693EB));
                q->linear = i == 1, e->stop = 0, e->fresh = hit = true;
            }
            x = tab.Right() + 4.4f;
        }
        if (q->linear) Stops(p, *q, *e, hit);
        else {                                      // the old colour and the new one
            const Box line{pad, 42, inner, 20};
            p.Fill(line, now().Opaque(), 6);
            p.Fill({line.x, line.y, line.w / 2, line.h}, e->before | 0xff000000, 6, ImDrawFlags_RoundCornersLeft);
            if (p.Click(p.Id("back"), {line.x, line.y, line.w / 2, line.h})) now() = Color::From(e->before), e->fresh = hit = true;
        }
        const Box field{pad, 72, inner, 104}, hue{pad, 188, inner, 10}, clear{pad, 210, inner, 10};
        Field(p, field, -12, 0, Color::Hsv(e->hue, 1, 1).Pack());
        if (p.Drag(p.Id("field"), field)) e->s = Along(p, field), e->v = 1 - unit((p.Mouse().y - field.y - thumb) / (field.h - 2 * thumb)), put();
        Ring(p, Place(field, e->s), lerp(field.Bottom() - thumb, field.y + thumb, e->v), now().Opaque());
        Field(p, hue, 5.1f, 1, white);
        if (p.Drag(p.Id("hue"), hue.Grow(0, 4))) e->hue = std::min(.9999f, Along(p, hue)), put();
        Ring(p, Place(hue, e->hue), hue.Center().y, Color::Hsv(e->hue, 1, 1).Pack());
        Field(p, clear, 5.1f, 2, now().Opaque());
        if (p.Drag(p.Id("clear"), clear.Grow(0, 4))) now().a = Along(p, clear), hit = true;
        Ring(p, Place(clear, now().a), clear.Center().y, now().Opaque());

        // how the value is written, and the kept colours
        constexpr float line = 244.2f;
        const Box kind{pad, line - 12, 44, 24};
        const bool open = p.IsOpen(p.Id("formats"));
        const float over = p.Go(p.Id("kind over"), p.Hot(kind) || open ? 1.f : 0.f, motion::hover);
        p.Text(kind.x - .3f, line, formats[size_t(e->format)], Ink(lerp(.6f, 1, over)), fPop);
        p.Symbol(44.6f, line, icon::chevronRight, Ink(lerp(.6f, 1, over)), 20, 1, open ? 90.f : 0.f);
        if (p.Click(p.Id("kind"), kind))
            OpenList(p, p.Id("formats"), {kind.x, kind.y, 96, kind.h}, 96, formats, [e](int i) { return e->format == i; }, [e](int i) { e->format = i; }, false);
        for (int i = 0; i < int(kept.size()); i++) {
            const Box chip = Box::Around({w - pad - 8 - 20.05f * float(int(kept.size()) - 1 - i), line}, 16, 16);
            const float on = p.Go(p.Id("kept", i), Same(kept[size_t(i)], now().Opaque()) ? 1.f : 0.f, motion::hover);
            const float lit = p.Go(p.Id("kept over", i), p.Hot(chip.Grow(2)) ? 1.f : 0.f, motion::hover);
            p.Fill(chip.Grow(.8f * lit), mix(kept[size_t(i)], white, on), -4.6f);
            if (on > 0) p.Fill(chip.Grow(-1.7f * on), popupFill, -3.4f), p.Fill(chip.Grow(-2.6f * on), kept[size_t(i)], -2.8f);
            if (!p.Click(p.Id("take", i), chip.Grow(2))) continue;
            const float a = now().a;
            now() = Color::From(kept[size_t(i)]), now().a = a, e->fresh = hit = true;
        }
        const Box value{pad, 262, 139.6f, 24}, share{153.3f, 262, 43.5f, 24};
        const float y = value.Center().y;
        p.Fill(value, Ink(.08f), -7), p.Fill(share, Ink(.08f), -7);
        p.Fill(Box::Around({21.2f, y}, 12.4f, 12.4f), now().Opaque(), -3.6f);
        e->text = Write(*e, now());                 // while it is edited the field shows its own text
        const float a = now().a;
        if (p.Field(p.Id("value"), {32, value.y, 112, value.h}, e->text, "", Ink(1), 0, fMark, ImGuiInputTextFlags_AutoSelectAll, 16) && Read(*e, now())) now().a = a, e->fresh = hit = true;
        p.Text(share.x + 6, y, "A", Ink(.36f), fValue);
        e->share = Format("%.0f", double(now().a * 100));
        const float sw = std::max(8.f, p.Width(e->share, fValue));
        if (p.Field(p.Id("share"), {share.Right() - 3.6f - sw, share.y, sw + 3, share.h}, e->share, "", Ink(1), 0, fValue, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll, 3) && !e->share.empty())
            now().a = unit(float(std::atof(e->share.c_str())) / 100), hit = true;
        if (IconButton(p, p.Id("keep"), 209.5f, y, icon::addGrid)) {
            const ImU32 color = now().Opaque();
            std::erase_if(kept, [&](ImU32 k) { return Same(k, color); });
            kept.push_back(color);
            if (kept.size() > 7) kept.erase(kept.begin());
        }
        if (hit && changed) changed();
    }, motion::paint);
}
} // namespace fluensia
