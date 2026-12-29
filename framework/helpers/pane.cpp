#include "../headers/pane.hpp"
#include "../headers/sky.hpp"

namespace fluensia {
namespace {
struct Material { float light, colour, grey; };         // how much of the brightness and of the colour comes through, grey that is added
constexpr Material launcherGlass[4]{{.549f, .897f, 14.6f}, {.462f, .754f, 17.4f}, {.375f, .612f, 20.0f}, {.299f, .488f, 21.9f}};
constexpr Material cardGlass[4]{{.530f, .878f, 26.0f}, {.445f, .801f, 29.6f}, {.345f, .655f, 33.8f}, {.245f, .510f, 38.0f}};
constexpr Material sideGlass[4]{{.514f, .885f, 26.2f}, {.455f, .818f, 24.3f}, {.360f, .686f, 29.4f}, {.262f, .554f, 34.4f}};
constexpr Material frameGlass{.468f, .777f, 13.0f};
constexpr Material plateGlass{.52f, .783f, 9.3f};                    // half of a near black over a pane of about 1.5 times its colour
constexpr float plateBlur = 50;             // units
constexpr ImU32 cardDim = hex(0x232323, .772f), sideDim = hex(0x181818, .7f);        // "Затемнение" at 100 per cent
constexpr ImU32 solidCard = hex(0x1D1D1D), solidSide = hex(0x181818);
constexpr float blackLess = 2.8f;           // over the black ground the cards take this much less grey

// the panes of this frame, for the plates on them
struct Drawn { ImVec2 from, to; Behind behind; Material glass; ImU32 veil, solid; float firm; };
std::vector<Drawn> drawn;
int drawnIn = -1;

void Remember(const Canvas& c, Box b, const Behind& behind, const Material& m, ImU32 veil = 0, ImU32 solid = 0, float firm = 0) {
    if (const int frame = ImGui::GetFrameCount(); drawnIn != frame) drawn.clear(), drawnIn = frame;
    drawn.push_back({c.P(b.x, b.y), c.P(b.Right(), b.Bottom()), behind, m, veil, solid, firm});
}
void Draw(const Canvas& c, Box b, float r, const Behind& behind, const Material& m, ImU32 veil, ImU32 solid, float firm, float left = 0) {
    if (!c.ctx->gpu || !behind.texture) return;
    Quad q = c.Make(b, r, c.ctx->gpu->Shader("pane"));
    q.texture[0] = behind.texture;
    q.Set(0, behind.from.x, behind.from.y, behind.to.x, behind.to.y).Set(1, m.light, m.colour, m.grey / 255, firm).Set(2, veil).Set(3, solid).Set(4, left * c.z);
    c.Effect(q);
    Remember(c, b, behind, m, veil, solid, firm);
}
ImVec4 Through(ImVec4 c, const Material& m) {           // what the glass makes of a colour
    const float y = .2126f * c.x + .7152f * c.y + .0722f * c.z;
    const auto one = [&](float v) { return unit(y * m.light + (v - y) * m.colour + m.grey / 255); };
    return {one(c.x), one(c.y), one(c.z), 1};
}
ImVec4 Over(ImVec4 c, ImU32 color, float a) {
    const ImVec4 q = ImGui::ColorConvertU32ToFloat4(color);
    return {lerp(c.x, q.x, a), lerp(c.y, q.y, a), lerp(c.z, q.z, a), 1};
}
int Level() { return std::clamp(look.blur, 1, 4) - 1; }
int Haze() { return std::clamp(look.haze, 1, 4) - 1; }
ImU32 Dim(ImU32 most) { return alpha(most, unit(look.dim / 100)); }
} // namespace

// "Плотные" changes the panes of the menu only, the launcher stays glass
void Pane(const Canvas& c, Box b, float r, float veil) { Draw(c, b, r, Blurred(c, b), launcherGlass[Haze()], alpha(black, veil), 0, 0); }
void FramePane(const Canvas& c, Box b, float r) { Draw(c, b, r, BlurredGradient(), frameGlass, 0, 0, 0); }
void SidePane(const Canvas& c, Box b, float r) {
    Draw(c, b, 0, Blurred(c, b), sideGlass[Level()], Dim(sideDim), solidSide, look.firmSide, r);
}
void CardPane(const Canvas& c, Box b, float r) {
    Material m = cardGlass[Level()];
    if (look.black) m.grey -= blackLess;
    Draw(c, b, r, Blurred(c, b), m, Dim(cardDim), solidCard, look.firm);
}
void Plate(const Canvas& c, Box b, float r, float strength) {
    const ImVec2 from = c.P(b.x, b.y), to = c.P(b.Right(), b.Bottom()), middle{(from.x + to.x) / 2, (from.y + to.y) / 2};
    const Drawn* on = nullptr;
    if (drawnIn == ImGui::GetFrameCount())
        for (const Drawn& d : drawn) if (middle.x > d.from.x && middle.x < d.to.x && middle.y > d.from.y && middle.y < d.to.y) on = &d;
    if (!on || !c.ctx->gpu) return c.Fill(b, alpha(plateColour, strength), r);
    // the pane below, blurred once more and half covered
    const Drawn d = *on;
    const float w = d.to.x - d.from.x, h = d.to.y - d.from.y;
    const struct { Material glass; ImU32 veil, solid; float firm; } what{d.glass, d.veil, d.solid, d.firm};
    const Behind behind = BlurredAgain(d.behind, {(from.x - d.from.x) / w, (from.y - d.from.y) / h, (to.x - from.x) / w, (to.y - from.y) / h}, b.w, b.h, plateBlur, ImHashData(&what, sizeof what),
        [&](ImVec4 q) { return Over(Over(Through(q, d.glass), d.veil, float(d.veil >> 24) / 255), d.solid, d.firm); });
    if (!behind.texture) return c.Fill(b, alpha(plateColour, strength), r);
    const float k = strength * 2;
    Draw(c, b, r, behind, {lerp(1, plateGlass.light, k), lerp(1, plateGlass.colour, k), plateGlass.grey * k}, 0, 0, 0);
}
void Lay(const Canvas& c, Box b, const Behind& behind, float light, float colour, float grey) { Remember(c, b, behind, {light, colour, grey}); }
void Keep(const Canvas& c, float blur) { if (c.ctx->gpu) c.ctx->gpu->Snapshot(c.dl, blur * c.z); }
} // namespace fluensia
