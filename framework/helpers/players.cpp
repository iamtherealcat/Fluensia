#include "../headers/players.hpp"
#include "../headers/host.hpp"
#include "../settings/layout.hpp"
#include "../settings/motion.hpp"
#include "../settings/options.hpp"
#include "../settings/words.hpp"
#include "../data/pages_ids.h"
#include "../headers/pictures.hpp"
#include "../headers/rows.hpp"
#include "../headers/icons.hpp"
#include "../headers/skins_shapes.hpp"

namespace fluensia {
namespace {
using namespace layout;
constexpr ImU32 soft = hex(0xEEEEEE), blue = hex(0x6E9DFF), purple = hex(0xA58BFF), pink = hex(0xFF89B5), yellow = hex(0xF5CA4F);
enum { gFilter, gEsp, gChams, gSelf };
enum { fTeam, fAll, fVisible, fRange };
enum { eBox, eBones, eHealth, eArmor, eName, eWeapon, eDistance, eFlags, eSteps, eArrows, eLine };
enum { cEnemy, cWall, cFriend, cHands, cGun };
enum { boxShape, boxWidth, boxFill };
enum { boneWidth, boneHead };
enum { flagBomb, flagBlind, flagScope, flagArmor };

constexpr Box preview{columnR, firstCard, columnW, 539}, wide{columnL, clipTop, 740, 562};
constexpr float footH = 40;                                 // the row under the figure
constexpr float nextLoad = .66f, firstPaint = .2f;          // seconds until another figure is there; until the first one is seen in one colour
constexpr Way popped{.13f, ease::cssOut};
constexpr float chooserW = 232, chooserH = 397.3f;
struct Tier { ImU32 from, to; };
constexpr Tier tiers[]{{hex(0x2F4FFB), hex(0x293371)}, {hex(0x752AFD), hex(0x412670)}, {hex(0xD618EA), hex(0x5D1566)}, {hex(0xF13636), hex(0x672528)}};     // Agent::Tier: corners of a card
constexpr float markGap = 1.5f;                             // before the grey end of a name
std::string_view MarkOf(const Agent& a) { return a.shelf == Agent::CT ? " · CT" : " · T"; }
} // namespace

Players::Players() {
    groups = {
        {"Фильтр", {
            Select(&icon::users3, "Команда", 0, {"Враги", "Свои", "Все"}),
            Toggle(&icon::person, "Все против всех").Hint("Свои тоже считаются врагами"),
            Toggle(&icon::eye, "Только видимые"),
            Slide(&icon::map, "Дальность", 60, 10, 100, "м")}},
        {"ESP", {
            Toggle(&icon::cube, "Рамка").Tint(purple).Key().Gear({
                Select(nullptr, "Вид", 0, {"Полная", "Углы", "Объёмная"}), Slide(nullptr, "Толщина", 1.5f, 1, 4, "", .5f, 1), Toggle(nullptr, "Заливка")}),
            Toggle(&icon::branch, "Скелет", true).Tint(soft).Key().Gear({
                Slide(nullptr, "Толщина", 2, 1, 4, "", .5f, 1), Toggle(nullptr, "Круг на голове", true)}),
            Toggle(&icon::heart, "Здоровье"), Toggle(&icon::shield, "Броня"), Toggle(&icon::idCard, "Имя", true),
            Toggle(&icon::target, "Оружие", true).Key().Gear({Toggle(nullptr, "Патроны"), Toggle(nullptr, "Название скина")}),
            Toggle(&icon::pin, "Дистанция", true),
            Toggle(&icon::flag, "Флаги", true).Hint("Короткие заметки справа").Key().Gear({
                Toggle(nullptr, "Бомба", true), Toggle(nullptr, "Ослеплён", true), Toggle(nullptr, "В прицеле"), Toggle(nullptr, "Броня и шлем")}),
            Toggle(&icon::wave, "Звук шагов").Hint("Круги на земле при шаге").Tint(blue), Toggle(&icon::arrowRight, "Стрелки за экраном", true).Hint("Где враг, которого не видно").Tint(pink),
            Toggle(&icon::link, "Линия к игроку").Hint("От края экрана к ногам").Tint(soft)}},
        {"Chams", {
            Toggle(&icon::person, "Враги").Tint(pink).Key().Gear({
                Select(nullptr, "Материал", 0, {"Плоский", "Металл", "Свечение"}), Slide(nullptr, "Плотность", 100, 20, 100, "%")}),
            Toggle(&icon::layers, "Враги за стеной", true).Hint("Цвет сквозь стены").Tint(blue), Toggle(&icon::users3, "Свои").Tint(yellow),
            Toggle(&icon::wand, "Руки").Tint(soft), Toggle(&icon::target, "Оружие в руках").Tint(yellow)}},
        {"Персонаж", {
            Toggle(&icon::thirdPerson, "Третье лицо").Hint("Камера за спиной").Key("Z", 1).Gear({Slide(nullptr, "Расстояние", 120, 50, 200), Toggle(nullptr, "Только с ножом")}),
            Toggle(&icon::ghost, "Прозрачный в прицеле", true).Hint("Модель не мешает целиться"), Toggle(&icon::eye, "Видеть ноги", true).Hint("Когда смотришь вниз")}}};
    for (auto& g : groups) for (auto& r : g.rows) r.Keep();
    spin = Toggle(nullptr, "Вращение").Same();
}
bool Players::Start(Gpu& gpu, Context&) {
    AddWords({{"Превью", "Preview"}, {"Вращение", "Rotation"}, {"Игрок", "Player"}, {"Ослеплён", "Blinded"}, {"В прицеле", "Scoped"}, {"Броня + шлем", "Armor + helmet"}, {"В руках", "In hands"}, {"Агенты CS2", "CS2 agents"},
              {"Модели", "Models"}, {"Сменить в скинах", "Change in skins"}, {"Фильтр", "Filter"}, {"Команда", "Team"}, {"Враги", "Enemies"}, {"Свои", "Friends"},
              {"Все против всех", "Free for all"}, {"Свои тоже считаются врагами", "Friends count as enemies as well"}, {"Только видимые", "Only visible"},
              {"Дальность", "Range"}, {"Рамка", "Box"}, {"Полная", "Full"}, {"Углы", "Corners"}, {"Объёмная", "3D"}, {"Толщина", "Thickness"}, {"Заливка", "Fill"},
              {"Скелет", "Skeleton"}, {"Круг на голове", "Circle on the head"}, {"Здоровье", "Health"}, {"Броня", "Armor"}, {"Имя", "Name"}, {"Оружие", "Weapon"},
              {"Патроны", "Ammunition"}, {"Название скина", "Name of the skin"}, {"Дистанция", "Distance"}, {"Флаги", "Flags"}, {"Короткие заметки справа", "Short notes on the right"},
              {"Бомба", "Bomb"}, {"Броня и шлем", "Armor and helmet"}, {"Звук шагов", "Footsteps"}, {"Круги на земле при шаге", "Circles on the ground at each step"}, {"Стрелки за экраном", "Arrows off screen"},
              {"Где враг, которого не видно", "Where an enemy is that cannot be seen"}, {"Линия к игроку", "Line to the player"}, {"От края экрана к ногам", "From the edge of the screen to the feet"},
              {"Материал", "Material"}, {"Плоский", "Flat"}, {"Металл", "Metal"}, {"Свечение", "Glow"}, {"Плотность", "Density"}, {"Враги за стеной", "Enemies behind walls"},
              {"Цвет сквозь стены", "A colour through walls"}, {"Руки", "Hands"}, {"Оружие в руках", "Weapon in hands"},
              {"Персонаж", "Character"}, {"Третье лицо", "Third person"}, {"Камера за спиной", "The camera behind your back"}, {"Расстояние", "Distance of the camera"},
              {"Только с ножом", "Only with a knife"}, {"Прозрачный в прицеле", "Transparent when scoped"}, {"Модель не мешает целиться", "The model does not get in the way"}, {"Видеть ноги", "See legs"}, {"Когда смотришь вниз", "When you look down"}});
    portraits.resize(Agents().size());
    return gpu.AddShader("points", ResourceText(SHADER_POINTS)) && gpu.AddShader("agent card", ResourceText(SHADER_AGENT_CARD)) && figure.Start(gpu);
}

void Players::Command(const std::vector<std::string>& w) {
    if (w.size() < 3) return;
    const float v = float(std::atof(w[2].c_str()));
    if (w[1] == "scroll") scroll = v;
    if (w[1] == "turn") yaw = v * pi / 180;
    if (w[1] == "agent") agent = std::clamp(int(v), 0, int(Agents().size()) - 1), wait = 0, load = 9;
    if (w[1] == "large") large = v != 0;
    if (w[1] == "chooser") choosing = v != 0;
}
void Players::Wear(int index) {
    if (index == agent) return;
    agent = index, wait = nextLoad, load = 0;
}

// ---------------------------------------------------------------- the preview
void Players::Overlay(const Canvas& stage, Box view, float zoom, float shown) {
    const Canvas c = stage.At(view.x, view.y).Scaled(zoom).Fade(shown);
    const auto& j = figure.joint;
    const Box b = figure.box;
    const auto whole = [](float v) { return std::round(v); };      // the texts jump by whole units
    if (const Row& r = At(gEsp, eSteps); r.on) {
        const ImVec2 at{(j[Figure::FootR].x + j[Figure::FootL].x) / 2, b.Bottom() - 14};
        for (int i = 0; i < 3; i++) {
            const float t = std::fmod(float(c.ctx->clock) * .7f + float(i) / 3, 1.f);
            ImVec2 ring[40];
            for (int k = 0; k < 40; k++) ring[k] = c.P(at.x + std::cos(float(k) * pi / 20) * (20 + 74 * t), at.y + std::sin(float(k) * pi / 20) * (5 + 19 * t));
            c.dl->AddPolyline(ring, 40, c.C(alpha(r.paint.First(), .9f * (1 - t))), ImDrawFlags_Closed, 1.5f * c.z);
        }
    }
    if (const Row& r = At(gEsp, eLine); r.on) c.Line(Figure::w / 2, Figure::h, b.x + b.w / 2, b.Bottom(), r.paint.First(), 1.5f);
    if (const Row& r = At(gEsp, eBox); r.on) {
        const ImU32 ink = r.paint.First();
        const float line = r.sub[boxWidth].value;
        const auto& e = figure.corner;
        if (r.sub[boxFill].on) c.Fill(b, alpha(ink, .12f));
        if (r.sub[boxShape].choice == 0) c.Frame(b, ink, 0, line);
        else if (r.sub[boxShape].choice == 1) {
            const float l = b.w * .22f;
            for (int i = 0; i < 4; i++) {
                const float x = i & 1 ? b.Right() : b.x, y = i & 2 ? b.Bottom() : b.y, dx = i & 1 ? -1.f : 1.f, dy = i & 2 ? -1.f : 1.f;
                c.Fill({std::min(x, x + l * dx), dy > 0 ? y : y - line, l, line}, ink), c.Fill({dx > 0 ? x : x - line, std::min(y, y + l * dy), line, l}, ink);
            }
        } else for (int i = 0; i < 8; i++) for (int bit = 1; bit < 8; bit *= 2) if (!(i & bit)) c.Line(e[i].x, e[i].y, e[i | bit].x, e[i | bit].y, ink, line);
    }
    if (const Row& r = At(gEsp, eBones); r.on) {
        const ImU32 ink = r.paint.First();
        const float line = r.sub[boneWidth].value;
        constexpr float head = 13.9f;
        using F = Figure;
        constexpr int bones[][2]{{F::Neck, F::Spine1}, {F::Spine1, F::Spine2}, {F::Spine2, F::Spine3}, {F::Spine3, F::Pelvis}, {F::Neck, F::ShoulderR}, {F::ShoulderR, F::ElbowR}, {F::ElbowR, F::HandR},
            {F::Neck, F::ShoulderL}, {F::ShoulderL, F::ElbowL}, {F::ElbowL, F::HandL}, {F::Pelvis, F::HipR}, {F::HipR, F::KneeR}, {F::KneeR, F::FootR}, {F::Pelvis, F::HipL}, {F::HipL, F::KneeL}, {F::KneeL, F::FootL}};
        for (const auto& k : bones) c.Line(j[k[0]].x, j[k[0]].y, j[k[1]].x, j[k[1]].y, ink, line);
        const ImVec2 h = j[F::Head], n = j[F::Neck];
        const bool circle = r.sub[boneHead].on;
        c.Line(h.x, h.y + (circle ? head : 0), n.x, n.y, ink, line);
        if (circle) c.Ring(h.x, h.y, head, ink, line * .95f);
    }
    constexpr float health = .84f, armor = .67f;
    if (At(gEsp, eHealth).on) {
        const Box bar{b.x - 7, b.y, 3, b.h};
        c.Fill(bar, hex(0x000000, .35f), 1.5f);
        c.Fill({bar.x, bar.y + bar.h * (1 - health), bar.w, bar.h * health}, hex(0x7BE08A), 1.5f);
        c.Text(bar.x - 4, bar.y + bar.h * (1 - health) + 4, "84", white, fKey, 1, 10 * espScale);
    }
    float below = b.Bottom();
    if (At(gEsp, eArmor).on) {
        const Box bar{b.x, below + 4, b.w, 3};
        c.Fill(bar, hex(0x000000, .35f), 1.5f);
        c.Fill({bar.x, bar.y, bar.w * armor, bar.h}, blue, 1.5f);
        below += 6;
    }
    // the texts beside him, larger or smaller with "Масштаб ESP"
    const float k = espScale, middle = whole(b.x + b.w / 2);
    if (At(gEsp, eName).on) c.Text(middle, whole(std::max(b.y - 5 - 12 * k, 14.f)), Word("Игрок"), white, fGroup, .5f, 12 * k);
    if (const Row& r = At(gEsp, eWeapon); r.on) {
        below += 18 * k;
        c.Text(middle, std::min(whole(below), Figure::h - 21), std::string("AWP") + (r.sub[1].on ? " | Dragon Lore" : "") + (r.sub[0].on ? "  5 / 30" : ""), white, fSmall, .5f, 11 * k);
    }
    if (At(gEsp, eDistance).on) {
        const Distance far_ = In(24);
        c.Text(middle, std::min(whole(below + 17 * k), Figure::h - 9), std::to_string(far_.number) + " " + std::string(Word(far_.unit)), hex(0xFFFFFF, .6f), fSmall, .5f, 11 * k);
    }
    if (const Row& r = At(gEsp, eFlags); r.on) {
        constexpr const char* notes[]{"C4", "Ослеплён", "В прицеле", "Броня + шлем"};
        float y = whole(std::max(b.y + 5.8f, 44.f));
        for (int i = 0; i < 4; i++) if (r.sub[size_t(i)].on) c.Text(whole(b.Right() + 8.6f), y, Word(notes[i]), white, fSmall, 0, 11 * k), y += 16 * k;
    }
}

void Players::Preview(const Canvas& c, Box card, bool big) {
    const Box view{card.x, card.y, card.w, card.h - footH};
    CardBox(c, card);
    Quad q = c.Make(view, 0, c.ctx->gpu ? c.ctx->gpu->Shader("points") : -1);
    c.Effect(q.Set(0, hex(0xFFFFFF, .04f)).Set(1, 12 * c.z, 1 * c.z, 6 * c.z));
    // turning: the pointer moves the man directly
    const Box grip{view.x, view.y + 36, view.w, view.h - 36};
    if (c.Drag(c.Id("turn"), grip)) yaw += ImGui::GetIO().MouseDelta.x / c.z * .0118f;
    else if (spin.on) yaw += 20 * pi / 180 * c.ctx->dt;

    // the figure keeps the proportions of its picture; the enlarged one is seen in the middle of the wide card
    const float zoom = view.h / Figure::h;
    const Box place = Box::Around(view.Center(), Figure::w * zoom, view.h), wideView = big ? view : place;
    if (wait <= 0) {
        Figure::Paint paint;
        const Row& filter = At(gFilter, fTeam);
        const Row& who = At(gChams, filter.choice == 1 ? cFriend : cEnemy);
        if (who.on) painted += c.ctx->dt;
        if (who.on && painted > firstPaint) paint.body = who.paint.First(), paint.material = who.sub.empty() ? 0 : who.sub[0].choice, paint.cover = who.sub.empty() ? 1 : who.sub[1].value / 100;
        if (const Row& r = At(gChams, cHands); r.on) paint.hands = r.paint.First();
        if (const Row& r = At(gChams, cGun); r.on) paint.gun = r.paint.First();
        else paint.gun = paint.body;
        figure.Draw(UINT(wideView.w * c.z + .5f), UINT(wideView.h * c.z + .5f), agent, yaw, float(c.ctx->clock), paint);
        const Clip in(c, view);
        in.Fade(1 - std::exp(-load / .014f)).Picture(figure.Picture(), wideView, 0);
        const float dim = c.Go(c.Id("dim"), c.IsOpen(c.Id("chooser")) ? .33f : 1.f, popped);
        Overlay(in, place, zoom, dim);
    }
    // name of the model, opens the chooser
    const Agent& a = Agents()[size_t(agent)];
    const ImGuiID chooser = c.Id("chooser"), chip = c.Id("chip");
    const std::string name = c.Fit(a.name, 120, fGroup);
    const std::string_view mark = MarkOf(a);
    const float nameW = c.Width(name, fGroup), markW = c.Width(mark, fGroup);
    const Box b{card.x + 10.5f, card.y + 10.3f, nameW + markW + 17 + markGap, 23.4f};
    const bool open = c.IsOpen(chooser);
    if ((c.Press(b.Grow(3)) || choosing) && !open) {        // opens as soon as the button goes down
        choosing = false;
        Popup& p = c.Open(chooser, {b.x, b.y, chooserW, chooserH}, [this](Canvas& k, Popup& me) { Chooser(k, me); });
        p.pos = c.P(b.x, card.y + 40);
        p.in = .14f, p.out = .105f;
    }
    const float lit = c.Go(sub(chip, 1), open || c.Hot(b) ? 1.f : 0.f, motion::hover);
    c.Fill(b, Ink(lerp(.08f, .12f, lit)), 7);
    c.Text(b.x + 7.4f, b.y + 11.1f, name, Ink(lerp(.6f, .97f, lit)), fGroup);
    c.Text(b.x + 7.4f + nameW + markGap, b.y + 11.1f, mark, Ink(lerp(.5f, .6f, lit)), fGroup);
    if (IconButton(c, c.Id("again"), card.Right() - 50.2f, card.y + 22.3f, icon::refresh)) yaw = 0, wait = nextLoad, load = 0;
    if (IconButton(c, c.Id("size"), card.Right() - 22.2f, card.y + 22.3f, big ? icon::xCircle : icon::expand)) large = !large;
    Divider(c.Fade(.14f), card.x + 14, view.Bottom(), card.w - 28);
    DrawRow(c, c.Id("spin"), card.x, view.Bottom() + footH / 2, card.w, spin);
}

// ---------------------------------------------------------------- the small window with the agents
void Players::AgentCard(const Canvas& c, int index, Box b, float loaded) {
    const Agent& a = Agents()[size_t(index)];
    const ImGuiID id = c.Id("agent", index);
    if (c.Click(id, b)) Wear(index);
    const bool mine = agent == index;
    const float on = c.Go(sub(id, 1), mine ? 1.f : 0.f, motion::flip);      // the size; the light changes at once
    const Canvas full = c.At(b.x + b.w / 2, b.y + b.h / 2).Scaled(1 + .03f * on), k = full.Fade(mine ? 1 : .68f);
    const Box r{-b.w / 2, -b.h / 2, b.w, b.h};
    const Tier& tone = tiers[a.tier];
    k.Shadow(r, -8, 4.5f, alpha(mix(tone.from, tone.to, .4f), lerp(.38f, .6f, on)), {0, 2});
    // everything on the ground is that of a large card of the page Скины, made smaller
    constexpr float large_ = 113.4f;
    const float m = b.w / large_;
    Quad q = k.Make(r, -8, k.ctx->gpu ? k.ctx->gpu->Shader("agent card") : -1);
    k.Effect(q.Set(0, tone.from).Set(1, tone.to).Set(2, k.z * m));
    {
        const Clip low(k, {r.x + 1, r.y + 109 * m, r.w - 2, r.h - 109 * m - 1});
        const auto mark = [&](const Shape& s, float x, float y, float scale) { low.Symbol(r.x + (x + s.w * scale / 2) * m, r.y + (y + s.h * scale / 2) * m, s, Ink(.055f), s.w * scale * m); };
        mark(icon::logo, -7.6f, 101.8f, .345f), mark(shape::word, 20.4f, 118.9f, .25f);
    }
    const Canvas p = full.Fade((mine ? 1 : .555f) * loaded);
    const int picture = PictureOf(Art::Agent, a.name);
    if (picture >= 0) p.Picture(Picture(Art::Agent, picture), {-38.65f, r.y + 1.8f, 77.3f, 58});
    else if (portraits[size_t(index)]) p.Picture(portraits[size_t(index)], {r.x, r.y + 7, b.w, 45});
    k.Symbol(r.Right() - 7, r.y + 8.7f, icon::logo, Ink(.45f), 4.9f);
    // the words get smaller until they fit into two lines
    constexpr float space = 55.4f, base = 11.5f;
    float size = 10.4f;
    std::vector<std::string> lines;
    for (;; size -= .2f) {
        lines = k.Wrap(a.name, space * base / size, fSign);
        if (size < 6 || (lines.size() < 3 && std::ranges::all_of(lines, [&](const std::string& l) { return k.Width(l, fSign) * size <= space * base; }))) break;
    }
    for (size_t n = 0; n < lines.size(); n++) k.Text(r.x + 4.5f, r.Bottom() - 5 - size * (.6f + 1.32f * float(lines.size() - 1 - n)), lines[n], white, fSign, 0, size);
}
void Players::Chooser(Canvas& c, Popup& me) {
    c.Begin();
    PopupBox(c, chooserW, chooserH);
    constexpr float left = 9.4f;
    const float loaded = look.motion ? ease::cssOut(unit((me.age - .045f) / .1f)) : 1;       // the pictures come last
    const Agent& a = Agents()[size_t(agent)];
    const std::string name = c.Fit(a.name, 124.5f, fGroup);
    c.Text(left, 20.8f, name, Ink(.97f), fGroup);
    c.Text(left + c.Width(name, fGroup) + markGap, 20.8f, MarkOf(a), Ink(.6f), fGroup);
    SegmentBar(c, c.Id("side"), chooserW - 10.6f, 21, std::vector<std::string>{"T", "CT"}, side, 56);
    float x = left + c.Text(left, 51, Word("В руках"), Ink(.6f), fGroup) + 4.1f;
    x += c.Text(x, 51, "AWP", Ink(.97f), fGroup) + 7.8f;
    c.Line(x, 45.2f, x, 57.2f, Ink(.97f), 1.1f);
    c.Text(x + 8.3f, 51, "Dragon Lore", Ink(.97f), fGroup);
    c.Text(left, 79.6f, Word("Агенты CS2"), Ink(.6f), fSmall);
    int n = 0;
    for (int i = 0; i < int(Agents().size()); i++)
        if (Agents()[size_t(i)].shelf == (side ? Agent::CT : Agent::T)) AgentCard(c, i, {9.8f + 72.6f * float(n % 3), 92.4f + 80.3f * float(n / 3), 66.5f, 74.3f}, loaded), n++;
    c.Text(left, 267.4f, Word("Модели"), Ink(.6f), fSmall);
    int m = 0;
    for (const Agent& k : Agents()) m += k.shelf == Agent::Models;
    {
        const Box view{0, 272, chooserW, 88};
        const Clip in(c, view);
        const float end = 9.8f * 2 + 72.6f * float(m) - 6.1f, at = Sideways(in, view, end);
        m = 0;
        for (int i = 0; i < int(Agents().size()); i++)
            if (Agents()[size_t(i)].shelf == Agent::Models) AgentCard(in, i, {9.8f + 72.6f * float(m++) - at, 280.8f, 66.5f, 74.3f}, loaded);
    }
    const Box foot{4, chooserH - 36, chooserW - 8, 32};
    const ImGuiID id = c.Id("foot");
    const float over = c.Go(sub(id, 1), c.Hot(foot) ? 1.f : 0.f, motion::hover);
    c.Fill(foot, Ink(.05f * over), 8);
    c.Text(15.6f, 376.2f, Word("Сменить в скинах"), Ink(lerp(.6f, 1, over)), fSmall);
    c.Symbol(209.8f, 376.9f, icon::chevronRight, Ink(lerp(.6f, 1, over)), 20);
    if (c.Click(id, foot)) lead = pSkins, me.open = false;
    const float e = me.open ? ease::cssOut(me.t) : 1 - ease::cssOut(1 - me.t);
    c.End({.box = {-40, -40, chooserW + 80, chooserH + 90}, .opacity = e, .scale = me.open ? lerp(.96f, 1, e) : 1, .pivot = {chooserW / 2, 0}});
}
// The row of models is wider than the window: the wheel moves it to the side, and so does dragging. Returns how far it is
float Players::Sideways(const Canvas& c, Box view, float end) {
    const float most = std::max(0.f, end - view.w);
    if (c.Over(view)) if (const float wheel = ImGui::GetIO().MouseWheel) strip -= wheel * 72.6f;
    strip = std::clamp(strip, 0.f, most);
    return c.Ease(c.Id("strip"), strip, 16);
}

// ---------------------------------------------------------------- the page
void Players::Draw(const Canvas& c, float age) {
    const bool enlarge = c.Go(c.Id("large"), large ? 1.f : 0.f, {.141f, ease::cssOut}) > 0;
    const float grown = c.Seen(c.Id("large"));
    if (wait > 0) wait -= c.ctx->dt;
    else load += c.ctx->dt;
    // cards without a picture of their own: one portrait per frame, before the figure is drawn with the same scene
    for (int i = 0; i < int(portraits.size()); i++) {
        const Agent& who = Agents()[size_t(i)];
        const UINT pw = UINT(66.5f * c.z + .5f), ph = UINT(45 * c.z + .5f);
        if (who.shelf == Agent::Elsewhere || PictureOf(Art::Agent, who.name) >= 0 || (portraits[size_t(i)] && portraitW == pw)) continue;
        if (portraitW != pw) portraitW = pw, std::ranges::fill(portraits, ImTextureID(0));
        portraits[size_t(i)] = figure.Portrait(i, pw, ph);
        break;
    }

    const float under = 1 - grown;
    if (under > 0) {
        if (enlarge) c.Begin();
        const Canvas k = c.Dead(large);
        {
            const Clip left(k, {sideW, clipTop, columnR - sideW - 4, menuH - clipTop});
            const ImGuiID id = left.Id("scroll");
            float end = firstCard;
            for (const auto& g : groups) end += CardHeight(g) + cardGap;
            if (scroll >= 0) left.ScrollTo(id, scroll), scroll = -1;
            const float at = left.Scroll(id, {sideW, clipTop, columnR - sideW - 4, menuH - clipTop}, end - cardGap + 16 - clipTop);
            float y = firstCard - at;
            for (int i = 0; i < int(groups.size()); i++) {
                Group& g = groups[size_t(i)];
                const float h = CardHeight(g);
                if (y - 30 < menuH && y + h > clipTop) {
                    const Part in(left, i, age, CardArea(columnL, y, columnW, h));
                    DrawGroup(in, columnL, y, g);
                }
                y += h + cardGap;
            }
        }
        {
            const Clip in(k, {columnR - 12, clipTop, menuW - columnR + 12, menuH - clipTop});
            GroupTitle(in, preview.x + 14, preview.y - titleUp, "Превью");
            if (!large) Preview(in, preview, false);
            else CardBox(in, preview);
        }
        if (enlarge) c.End({.box = {sideW, 0, menuW - sideW, menuH}, .opacity = under, .blur = 4 * grown});
    }
    if (large) {
        c.Begin();
        Preview(c.In("wide"), wide, true);
        c.End({.box = {sideW, 0, menuW - sideW, menuH}, .opacity = grown});
    }
}
} // namespace fluensia
