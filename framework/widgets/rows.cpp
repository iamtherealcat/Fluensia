#include "../headers/rows.hpp"
#include "../settings/motion.hpp"
#include "../settings/words.hpp"
#include "../headers/icons.hpp"
#include "../headers/picker.hpp"

namespace fluensia {
namespace {
constexpr float iconX = 22, textX = 39.8f, inset = 14, smallInset = 9.6f, pitch = 28;

// the small rows behind a gear
void OpenSub(const Canvas& c, ImGuiID id, Box b, Row& r) {
    constexpr float w = 231, line = 30, pad = 5.5f;
    Row* row = &r;
    OpenUnder(c, id, b, w, line * float(r.sub.size()) + 2 * pad, [row](Canvas& p, Popup&) {
        for (int i = 0; i < int(row->sub.size()); i++) DrawRow(p, p.Id("sub", i), 0, pad + line * (float(i) + .5f), w, row->sub[size_t(i)], true);
    });
}
} // namespace

float CardHeight(const Group& g) { return g.head + rowH * float(g.rows.size()) + 2 * cardPad; }

void DrawRow(const Canvas& stage, ImGuiID id, float x, float y, float w, Row& r, bool narrow) {
    const float edge = narrow ? smallInset : inset;
    const Box all{x, y - (narrow ? 15.f : rowH / 2), w, narrow ? 30.f : rowH};
    const bool over = stage.Hot(all) || (stage.ctx->active == sub(id, 3) && stage.Over(all));        // also while its slider is dragged
    const float lit = stage.Go(sub(id, 2), over ? 1.f : 0.f, motion::hover), strength = stage.Go(sub(id, 12), r.dead ? .45f : 1.f, motion::dim);
    // a row that is held as a whole gets darker
    const float held = r.kind == Row::Link ? stage.Go(sub(id, 14), Held(stage, sub(id, 13)) ? .8f : 1.f, motion::press) : 1;
    const Canvas c = stage.Fade(strength * held).Dead(r.dead), k = stage.Fade(held);
    r.pressed = false;
    float right = x + w - edge;
    switch (r.kind) {
    case Row::Toggle: right -= Switch(c, sub(id, 3), right, y, r.on); break;
    case Row::Slide: right -= Slider(c, sub(id, 3), right, y, r, narrow ? shortTrack : longTrack); break;
    case Row::Link: right -= LinkValue(c, sub(id, 3), right, y, r, over); break;
    case Row::Select: right -= SelectBox(c, sub(id, 3), right, y, r, narrow ? 124.f : selectW); break;
    case Row::Segment: right -= r.icons.empty() ? SegmentBar(c, sub(id, 3), right, y, r.options, r.choice, r.wide) : SegmentBar(c, sub(id, 3), right, y, r.icons, r.choice); break;
    case Row::Press: {
        const float bw = c.Width(Word(r.text), fPush) + 32;
        r.pressed = PushButton(c, sub(id, 3), {right - bw, y - 14, bw, 28}, r.text);
        right -= bw;
        break;
    }
    case Row::Act: r.pressed = r.act && IconButton(c, sub(id, 3), right - 14, y, *r.act, 1, 20, 28, .09f), right -= 28; break;
    case Row::Swatch: right += 12; break;
    default: break;
    }
    // small buttons before the control, from the right to the left
    float at = right - (r.kind == Row::Segment ? 24.f : 20.f);
    const auto button = [&](int key, const Shape& shape, float ink, const std::function<void(ImGuiID, Box)>& open) {
        const ImGuiID window = sub(id, key + 1);
        const float held = c.IsOpen(window) ? .08f : 0.f;
        if (IconButton(c, sub(id, key), at, y, shape, held > 0 ? 1 : ink, 20, 24, held)) open(window, Box::Around({at, y}, 24, 24));
        at -= pitch;
    };
    if (r.gear || r.dots) button(4, r.dots ? icon::dots : icon::gear, .57f, [&](ImGuiID window, Box b) { OpenSub(c, window, b, r); });
    if (r.keys) button(6, icon::keyboard, r.bind.key.empty() ? .35f : 1.f, [&](ImGuiID window, Box b) { OpenBind(c, window, b, r.bind); });
    if (r.painted) {
        const float shown = r.kind == Row::Toggle ? c.Go(sub(id, 11), r.on ? 1.f : .2f, motion::flip) : 1;
        if (SwatchBox(c, sub(id, 8), at, y, r.paint, shown)) OpenPicker(c, sub(id, 9), Box::Around({at, y}, 24, 24), r.paint);
        at -= pitch;
    }
    const float warn = c.Go(sub(id, 10), r.Changed() ? 1.f : 0.f, motion::flip);
    if (warn > 0) c.Fade(warn).Symbol(at, y, icon::alert, Ink(.6f), 20);

    // the whole row belongs to a value with an arrow, but its small buttons come first
    if (r.kind == Row::Link && c.Click(sub(id, 13), all)) r.pressed = true, OpenLink(c, sub(id, 3), x + w - edge, y, r);

    const bool off = r.rest || (r.kind == Row::Toggle && !r.on);
    const float words = stage.Go(sub(id, 1), r.dead ? (r.rest ? .27f : r.needs.empty() ? .6f : .45f) : off ? .6f : 1.f, r.dead ? motion::dim : motion::flip);
    float left = x + edge - (narrow ? .6f : 0);
    if (r.icon) k.Symbol(x + iconX, y, *r.icon, Ink(lerp(words * .58f, 1, lit)), 20), left = x + textX;
    k.Text(left, y, Word(r.label), Ink(words), narrow ? fPop : fRow);
    if (!r.hint.empty()) Tooltip(stage, id, all, r.hint, over);
}

float DrawGroup(const Canvas& c, float x, float y, Group& g, float w) {
    const Canvas k = c.In(g.title.c_str());
    const float h = CardHeight(g);
    g.tool = -1;
    for (int i = int(g.tools.size()); i-- > 0;)
        if (IconButton(k, k.Id("tool", i), x + w - inset - 11.7f - pitch * float(int(g.tools.size()) - 1 - i), y - titleUp, *g.tools[size_t(i)], .6f, 20, 24)) g.tool = i;
    CardBox(k, {x, y, w, h});
    for (int i = 0; i < int(g.rows.size()); i++) {     // downwards: a tooltip covers the row above
        const float top = y + g.head + cardPad + rowH * float(i);
        if (i || g.head > 0) Divider(k, x + inset, top, w - 2 * inset);
        DrawRow(k, k.Id("row", i), x, top + rowH / 2, w, g.rows[size_t(i)]);
    }
    GroupTitle(k, x + inset, y - titleUp, g.title);     // the hint of the first row goes behind it
    return h;
}
} // namespace fluensia
