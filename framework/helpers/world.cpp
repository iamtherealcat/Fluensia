#include "../headers/world.hpp"
#include "../headers/host.hpp"
#include "../settings/layout.hpp"
#include "../settings/motion.hpp"
#include "../settings/plural.hpp"
#include "../data/pages_ids.h"
#include "../headers/pictures.hpp"
#include "../headers/rows.hpp"

namespace fluensia {
namespace {
using namespace layout;
constexpr float tileW = 177, tileH = 100, tileGapX = 10, tileGapY = 12, tileRound = 12, cell = 8, chipPad = 8.3f;
constexpr float lineAt[]{2.57f, 3.58f}, lineTop = 6.05f, blockShift = 4.15f;       // the grid of a picture, in the left and the right column
constexpr float firstGroup = firstCard;
enum { gOwn, gSky, gLight, gFog, gThings };
constexpr motion::Pace over{.17f, ease::cssOut}, press{.07f, ease::cssOut}, blur{.4f, {.33f, 1, .68f, 1}};

// the globe of "Глобально", drawn in cells from the ninth column and the second row on: 1 dim, 2 bright
constexpr const char* globe[]{"   1111   ", "  222222  ", " 21122112 ", "1111221111", "2222222222", "1111221111", " 22222222 ", " 21111112 ", "  221122  "};

std::vector<Group> Settings(const char* name, bool global) {
    return {
        {name, {global ? Choose(Row::Plain, nullptr, "Без своей настройки", 0, {}) : Toggle(nullptr, "Своя настройка")}},
        {"Небо", {
            Select(nullptr, "Скайбокс", 0, {"Как в игре", "Ночь", "Закат", "Облака", "Космос", "Пустота"}),
            Toggle(nullptr, "Цвет неба").Tint(hex(0x6E9DFF)).Same()}},
        {"Освещение", {
            Slide(nullptr, "Яркость мира", 100, 20, 200, "%").Same(),
            Toggle(nullptr, "Цвет мира").Tint(hex(0xA58BFF)).Same(),
            Select(nullptr, "Время суток", 0, {"Как в игре", "Утро", "День", "Закат", "Ночь"})}},
        {"Туман", {
            Toggle(nullptr, "Туман").Same(),
            Slide(nullptr, "Плотность", 30, 0, 100, "%").Rest().Same(),
            Swatch(nullptr, "Цвет", hex(0xEEEEEE)).Rest()}},
        {"Предметы", {
            Toggle(nullptr, "Выпавшее оружие").Tint(hex(0xF5CA4F)).Same(),
            Toggle(nullptr, "Гранаты").Tint(hex(0xFF89B5)).Same(),
            Toggle(nullptr, "Бомба").Tint(hex(0xFF9F5C)).Same()}}};
}
} // namespace

World::World() {
    constexpr const char* names[]{"Глобально", "Mirage", "Dust II", "Inferno", "Nuke", "Ancient", "Anubis", "Vertigo", "Overpass", "Train", "Office", "Italy", "Main Menu"};
    for (int i = 0; i < int(std::size(names)); i++) places.push_back({names[i], i > 0 && i < 12 ? i - 1 : -1, fluensia::Settings(names[i], i == 0)});
    const auto row = [&](int place, int group, int index) -> Row& { return places[size_t(place)].groups[size_t(group)].rows[size_t(index)]; };
    for (int i : {1, 2, 3, 4, 5, 8, 9}) row(i, gOwn, 0).on = true;
    row(1, gSky, 0).choice = 2, row(1, gLight, 0).value = 110, row(1, gLight, 1).on = true, row(1, gLight, 1).paint = Paint::Of(hex(0xFF9F5C)), row(1, gLight, 2).choice = 3;
    for (int i : {3, 9}) row(i, gSky, 1).on = true;
    row(8, gSky, 0).choice = 4;
}
bool World::Start(Gpu& gpu, Context&) {
    AddWords({{"Карты", "Maps"}, {"Глобально", "Global"}, {"своё", "own"}, {"Своя настройка", "Own settings"}, {"Без своей настройки", "Without own settings"}, {"карта", "map"}, {"карты", "maps"}, {"карт", "maps"},
              {"Небо", "Sky"}, {"Скайбокс", "Skybox"}, {"Цвет неба", "Sky colour"}, {"Как в игре", "As in game"}, {"Облака", "Clouds"}, {"Космос", "Space"}, {"Пустота", "Void"}, {"Утро", "Morning"},
              {"Освещение", "Lighting"}, {"Яркость мира", "World brightness"}, {"Цвет мира", "World colour"}, {"Время суток", "Time of day"}, {"Туман", "Fog"}, {"Плотность", "Density"}, {"Цвет", "Colour"},
              {"Предметы", "Items"}, {"Выпавшее оружие", "Dropped weapons"}, {"Гранаты", "Grenades"}, {"Бомба", "Bomb"}});
    return gpu.AddShader("map", ResourceText(SHADER_MAP));
}
void World::Command(const std::vector<std::string>& w) {
    if (w.size() < 3) return;
    if (w[1] == "pick") chosen = std::clamp(std::atoi(w[2].c_str()), 0, int(places.size()) - 1);
    if (w[1] == "scroll") scroll = float(std::atof(w[2].c_str()));
}

void World::Tile(const Canvas& c, int index, Box b) {
    const Place& p = places[size_t(index)];
    const ImGuiID id = c.Id("tile", index);
    if (c.Click(id, b)) chosen = index;
    const bool on = chosen == index, held = c.live && c.ctx->pressed == id && ImGui::GetIO().MouseDown[0];
    // chosen it is sharp at once, left it falls back into blocks
    if (on) c.Put(sub(id, 1), 1);
    const float sharp = c.Go(sub(id, 1), on ? 1.f : 0.f, blur), lit = c.Go(sub(id, 2), c.Hot(b) ? 1.f : 0.f, over), down = c.Go(sub(id, 3), held ? 1.f : 0.f, press);
    const float shown = lerp(.78f, 1, std::max(lit, sharp));
    const Canvas k = c.At(b.x + b.w / 2, b.y + b.h / 2).Scaled(1 - .015f * down).Moving(down > 0).At(-b.w / 2, -b.h / 2);
    const Box all{0, 0, b.w, b.h};
    const ImTextureID picture = p.picture >= 0 ? Picture(Art::Map, p.picture) : 0;
    CardBox(k, all);
    if (index == 0) {
        for (int y = 0; y < int(std::size(globe)); y++) for (int x = 0; globe[y][x]; x++)
            if (globe[y][x] != ' ') k.Fill({float(x + 6) * cell + .5f, float(y + 1) * cell + .5f, cell - 1, cell - 1}, Ink((globe[y][x] == '2' ? .325f : .125f) * shown));
    }
    Quad q = k.Make(all, -tileRound, k.ctx->gpu ? k.ctx->gpu->Shader("map") : -1);
    const float line = picture ? lineAt[index % 2] : 0;
    q.texture[0] = picture;
    q.Set(0, shown, sharp, picture ? 1.f : 0.f, .04f + .05f * lit).Set(1, cell * k.z, line * k.z, (picture ? lineTop : 0) * k.z, k.z).Set(2, (line + blockShift) * k.z, .35f, .85f);
    k.Effect(q);

    // name and mark
    const float aside = picture ? line - lineAt[1] : 0;     // of all that lies on a picture, in the left column
    const Box chip{8.1f + aside, picture ? 72 : 69.8f, k.Width(Word(p.name), fRow) + 2 * chipPad, 21.9f};
    k.Fill(chip, hex(0x181818, .7f * shown * (1 - sharp)), -8);
    k.Fill(chip, alpha(look.tone, sharp), -8);
    k.Text(chip.x + chipPad, chip.Center().y, Word(p.name), mix(Ink(.98f * shown), look.ink, sharp), fRow);
    const float own = k.Go(sub(id, 4), Own(index) ? 1.f : 0.f, motion::flip);
    if (own > 0) {
        const float mw = k.Width(Word("своё"), fSmall) + 2 * chipPad;
        const Box mark{b.w - 7.3f - mw + aside, 6.2f, mw, 21.7f};
        k.Fill(mark, hex(0x181818, .7f * shown * own), -8);
        k.Text(mark.Center().x, mark.Center().y, Word("своё"), Ink(.6f * shown * own), fSmall, .5f);
    }
}
void World::Settings(const Canvas& stage, float age) {
    const Box view{columnR - 12, clipTop, menuW - columnR + 12, menuH - clipTop};
    const Clip c(stage.In(chosen), view);                   // every map has its own controls, so nothing slides when another one is chosen
    auto& groups = Groups();
    const bool usable = chosen == 0 || Own(chosen);
    const float free = c.Go(c.Id("free"), usable ? 1.f : 0.f, motion::dim);
    const bool fog = groups[gFog].rows[0].on;
    for (int i = gSky; i < int(groups.size()); i++) for (auto& r : groups[size_t(i)].rows) r.rest = !usable || (i == gFog && &r != &groups[gFog].rows[0]);
    groups[gFog].rows[1].dead = groups[gFog].rows[2].dead = !fog;
    float end = firstGroup;
    for (const auto& g : groups) end += CardHeight(g) + cardGap;
    const ImGuiID id = c.Id("scroll");
    float y = firstGroup - c.Scroll(id, view, end - cardGap + 16 - clipTop);
    for (int i = 0; i < int(groups.size()); i++) {
        Group& g = groups[size_t(i)];
        const float h = CardHeight(g);
        if (y - 30 < menuH && y + h > clipTop) {
            const Part in(c, i + 1, age, CardArea(columnR, y, columnW, h));
            const Canvas& all = in;
            if (i && free < 1) {                            // the glass of a group that is not in use stays, only a little of the sharp sky shines through
                const Box card{columnR, y, columnW, h};
                CardBox(all.Fade(.52f), card);
                all.Fill(card, hex(0x000000, .245f), -14);
            }
            DrawGroup(i ? all.Fade(lerp(.6f, 1, free)).Dead(free < .5f) : all, columnR, y, g);
            if (!i && !chosen) {
                int without = 0;
                for (int k = 1; k < int(places.size()); k++) without += !Own(k);
                in.Text(columnR + columnW - 14, y + cardPad + rowH / 2, Format("%d %s", without, std::string(Plural(without, "карта", "карты", "карт")).c_str()), Ink(.6f), fRow, 1);
            }
        }
        y += h + cardGap;
    }
}
void World::Draw(const Canvas& c, float age) {
    {
        const Box view{sideW, clipTop, columnR - sideW - 6, menuH - clipTop};
        const Clip in(c, view);                             // the maps come with the page itself, the groups beside them one after another
        const ImGuiID id = in.Id("scroll");
        const int rows = int(places.size() + 1) / 2;
        if (scroll >= 0) in.ScrollTo(id, scroll), scroll = -1;
        const float at = in.Scroll(id, view, firstCard - clipTop + float(rows) * (tileH + tileGapY) - tileGapY + 16), top = firstCard - at;
        GroupTitle(in, columnL + 14, top - titleUp, "Карты");
        for (int i = 0; i < int(places.size()); i++) {
            const Box b{columnL + float(i % 2) * (tileW + tileGapX), top + float(i / 2) * (tileH + tileGapY), tileW, tileH};
            if (b.y < menuH && b.Bottom() > clipTop) Tile(in, i, b);
        }
    }
    Settings(c, age);
}
} // namespace fluensia
