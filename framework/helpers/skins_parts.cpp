#include "../headers/skins_parts.hpp"
#include "../data/ids.h"
#include "../data/skins_ids.h"
#include "../headers/controls.hpp"
#include "../headers/icons.hpp"
#include "../headers/skins_shapes.hpp"

namespace fluensia {
using namespace skins;
namespace {
ImTextureID watermark = 0;

// The mark and the name of the program, large and half below the card
ImTextureID Watermark(Gpu& gpu) {
    constexpr float k = 4;
    constexpr int w = int(cardW * k), h = int(cardH * k);
    std::vector<float> mark, word;
    Cover(icon::logo, .345f * k, 1, -7.6f * k, 96.2f * k, w, h, mark);
    constexpr float size = 25;
    Cover(shape::word, size / 100 * k, 1, 24.4f * k, (131.3f - .72f * size) * k, w, h, word);
    std::vector<uint32_t> out(size_t(w) * size_t(h));
    const size_t from = size_t(103.5f * k) * size_t(w);         // the upper part of the mark is hidden
    for (size_t i = 0; i < out.size(); i++) out[i] = 0x00ffffff | (i < from ? 0 : uint32_t(std::max(mark[i], word[i]) * 255 + .5f)) << 24;
    return gpu.Create(w, h, out.data(), true);
}

struct Fitted { std::string line[2]; float size = 0; int count = 1; };
// A name in one or two lines: it breaks between words and gets smaller until its longest word fits, then it is cut
Fitted FitName(const Canvas& c, std::string_view name, float width) {
    const float full = c.ctx->faces[sName].size;
    Fitted f;
    for (float size = full;; size -= .25f) {
        const bool last = size <= full - 2.5f;
        f.size = size;
        if (c.Width(name, sName, size) <= width) { f.line[0] = name, f.count = 1; return f; }
        const auto lines = c.Wrap(name, width, sName, size);
        const bool fits = lines.size() == 2 && c.Width(lines[0], sName, size) <= width && c.Width(lines[1], sName, size) <= width;
        if (fits || last) {
            f.count = 2, f.line[0] = lines[0];
            const size_t at = std::min(name.size(), lines[0].size() + 1);
            f.line[1] = c.Fit(name.substr(at), width, sName, size);
            if (f.line[1].empty()) f.line[0] = c.Fit(name, width, sName, size), f.count = 1;
            return f;
        }
    }
}
} // namespace

void SkinFonts(FontSet& f) {
    f.Add(sBadge, FONT_700, 9.4f, -.07f);
    f.Add(sName, FONT_700, 12, 0);
    f.Add(sHead, FONT_600, 15, 0);
    f.Add(sSkin, FONT_600, 15, -.25f);
    f.Add(sSub, FONT_600, 12, -.1f);
    f.Add(sPill, FONT_700, 9.5f, 0);
    f.Add(sWear, FONT_600, 11, 0);
    f.Add(sTab, FONT_700, 11.3f, 0);
    f.Add(sButton, FONT_600, 14, 0);
}
bool SkinCards(Gpu& gpu) {
    watermark = Watermark(gpu);
    return gpu.AddShader("skins card", ResourceText(SHADER_SKIN_CARD));
}

Arrive::Arrive(const Canvas& c, Box b, const Coming& in) : Canvas(c), box(b), blurred(in.soft) {
    const Way& way = in.soft ? skins::motion::partIn : skins::motion::cardIn;
    shown = !look.motion ? float(in.seconds >= 0) : std::min(1.f, way.curve(unit(in.seconds / way.seconds)) / std::max(in.page, .01f));
    open = shown > 0 && shown < 1 && c.ctx->gpu;
    if (open) c.Begin();
}
Arrive::~Arrive() {
    if (!open) return;
    const float left = 1 - shown;
    const Canvas& c = *this;
    c.End({.box = box.Grow(20), .opacity = shown, .blur = blurred ? 6.2f * left * left : 0, .scale = 1 - .04f * left, .pivot = box.Center(), .shift = {0, 5.85f * left}});
}

CardHit SkinCard(const Canvas& stage, ImGuiID id, float x, float y, const CardFace& f) {
    const Box place{x, y, cardW, cardH};
    CardHit hit = CardHit::None;
    const bool over = stage.Hot(place);
    const float t = stage.Go(sub(id, 1), over && f.wears && !f.worn ? 1.f : 0.f, skins::motion::hover);
    const float light = stage.Go(sub(id, 2), over ? 1.f : 0.f, skins::motion::hover), big = stage.Go(sub(id, 3), f.chosen ? 1.f : 0.f, skins::motion::chosen);
    const Box pill{8, 92.3f, 97.33f, 26};
    constexpr float wide = cardW - 14;                  // for the name, without the round button beside it
    if (f.wears && !f.worn && stage.Click(sub(id, 4), pill.Move(x, y))) hit = CardHit::Wear;
    else if (stage.Click(id, place)) hit = CardHit::Open;

    const float k = 1 + .03f * big;
    const Canvas c = stage.At(x + cardW / 2, y + cardH / 2).Scaled(k).At(-cardW / 2, -cardH / 2).Moving(big > 0);
    const Box all{0, 0, cardW, cardH};
    const RarityLook& tone = rarities[f.rarity];
    c.Shadow(all, -cardRound, 7, f.stock ? hex(0x000000, .25f) : alpha(mix(tone.from, tone.to, .5f), .3f + .2f * big), {0, 3.5f});
    if (f.stock) c.Gradient(all, tone.from, tone.to, -cardRound, .7f, .7f);
    else {
        Quad q = c.Make(all, -cardRound, c.ctx->gpu ? c.ctx->gpu->Shader("skins card") : -1);
        q.texture[0] = watermark;
        c.Effect(q.Set(0, tone.from).Set(1, tone.to).Set(2, c.z, 1, .04f));
    }
    if (light > 0 && (f.opens || f.stock)) c.Fill(all, Ink(.05f * light), -cardRound);
    if (f.stock) {
        const float mx = cardW / 2, my = cardH / 2;
        c.Line(mx - 4.6f, my, mx + 4.6f, my, Ink(.95f), .95f), c.Line(mx, my - 4.6f, mx, my + 4.6f, Ink(.95f), .95f);
    } else {
        if (f.silhouette && f.loaded < 1) c.Moving().Symbol(59, 60.5f, *f.silhouette, Ink(.2f * (1 - f.loaded)), 84, 1, -12);
        if (f.picture) {
            const float fits = lerp(1, f.person && t > 0 ? FitName(c, f.name, wide).count > 1 ? .376f : .644f : 1, t);
            const Box& b = cardPicture;
            c.Picture(f.picture, {b.Center().x - b.w / 2 * fits, 28.6f + (b.y - 28.6f) * fits, b.w * fits, b.h * fits}, 0, Ink(f.loaded));
        }
        c.Symbol(101.2f, 14.7f, icon::logo, Ink(.45f), icon::logo.w * .136f);
    }
    // the weapon
    const float badge = c.Width(f.badge, sBadge) + 12.4f;
    c.Fill({7.6f, 7.8f, badge, 16}, Ink(.2f), -5);
    c.Text(13.8f, 15.6f, f.badge, Ink(1), sBadge);
    // the skin; under the pointer it stands above the wide button, in the same lines
    const bool brush = f.wears && !f.worn && !f.stock;
    const auto name = [&](const Canvas& k, float bottom, float width) {
        const Fitted n = FitName(k, f.name, width);
        const float line = 17.1f * n.size / k.ctx->faces[sName].size;
        for (int i = 0; i < n.count; i++) k.Text(8 - f.back, bottom - line * float(n.count - 1 - i), n.line[i], Ink(1), sName, 0, n.size);
    };
    if (t < 1) name(c.Fade(1 - t), 109.5f, brush ? 68 : wide);
    if (t > 0) name(c.Fade(t), 79.6f, wide);
    if (brush && t < 1) {
        const Canvas b = c.Fade(1 - t);
        b.Fill({83.33f, 96.4f, 22, 22}, Ink(.2f), -6);
        b.Symbol(94.33f, 107.4f, shape::brush, Ink(.95f), 14);
    }
    if (t > 0) {
        const Canvas b = c.Fade(t);
        b.Fill(pill, Ink(.14f), -7);
        b.Fill({12, 96.3f, 18, 18}, Ink(.14f), -5);
        b.Symbol(21, 105.3f, shape::brush, Ink(.95f), 12);
        b.Text(33.5f, 105.3f, b.Fit("Надеть скин", 53, sPill), Ink(1), sPill);
        b.Symbol(96.5f, 105.3f, icon::chevronRight, Ink(.9f), 18);
    }
    return hit;
}

bool WearBar(const Canvas& c, ImGuiID id, Box b, float& wear) {
    constexpr float gap = 2;                            // between the five parts, they share the rest
    const float whole = b.w - 4 * gap;
    const auto place = [&](float w) { return w * whole + gap * float(StepOf(w)); };
    const auto value = [&](float x) {
        float v = 0, from = 0;
        for (int i = 0; i < 5; i++) {
            const float start = from * whole + gap * float(i);
            if (x >= start) v = std::min((x - gap * float(i)) / whole, wearSteps[i].to);
            from = wearSteps[i].to;
        }
        return unit(v);
    };
    const bool held = c.Drag(id, b.Grow(6, 8));
    if (held) wear = std::round(value(c.Mouse().x - b.x) * 100) / 100;
    const float seen = c.Ease(sub(id, 1), held ? std::clamp(c.Mouse().x - b.x, 0.f, b.w) : place(wear), 30);
    const int now = StepOf(wear);
    float from = 0;
    for (int i = 0; i < 5; i++) {
        const WearStep& s = wearSteps[i];
        const float on = c.Go(sub(id, 10 + i), i == now ? 1.f : 0.f, skins::motion::hover);
        const Box part{b.x + from * whole + gap * float(i), b.y, (s.to - from) * whole, b.h};
        c.Fill(part, alpha(s.color, lerp(.62f, 1, on)), 2.5f);
        c.Text(part.Center().x - .6f, b.y + 23.8f, s.code, mix(Ink(.36f), s.color, on), sWear, .5f);
        from = s.to;
    }
    const Box knob = Box::Around({b.x + seen, b.Center().y}, 10, 16);
    c.Shadow(knob, 4, 1.6f, hex(0x000000, .3f), {0, 1});
    c.Fill(knob, white, 4);
    return held;
}
bool Slot(const Canvas& c, ImGuiID id, Box b, ImTextureID picture, float size) {
    const float over = c.Go(sub(id, 1), c.Hot(b) || c.IsOpen(sub(id, 9)) ? 1.f : 0.f, skins::motion::hover);
    c.Fill(b, Ink(.09f + .05f * over), -8);
    if (picture) c.Picture(picture, Box::Around(b.Center(), size, size));
    else c.Symbol(b.Center().x, b.Center().y, icon::stepPlus, Ink(lerp(.5f, .9f, over)), 20);
    return c.Click(id, b);
}
void RarityLine(const Canvas& c, Box card, float r, ImU32 color) {
    // the card itself in this colour, seen only at its lower end
    const Clip k(c, {card.x, card.Bottom() - 2.5f, card.w, 2.5f});
    k.Fill(card, mix(color, hex(0x70787A), .16f), r);
}
} // namespace fluensia
