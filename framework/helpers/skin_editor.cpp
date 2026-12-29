#include "../headers/skins.hpp"
#include "../headers/pane.hpp"
#include "../headers/pictures.hpp"
#include "../headers/rows.hpp"
#include "../headers/skins_parts.hpp"
#include "../settings/words.hpp"
#include "../headers/figure.hpp"
#include "../headers/hands.hpp"
#include "../headers/skins_gallery.hpp"
#include "../headers/icons.hpp"
#include "../headers/picker.hpp"
#include "../headers/skins_shapes.hpp"

namespace fluensia {
using namespace skins;
namespace {
enum class Level { Overview, Knives, Gloves, Weapon, Agents };
struct Place {                                                      // a page: weapon only with Level::Weapon
    Level level = Level::Overview;
    int weapon = -1;
    bool operator==(const Place&) const = default;
};
enum class View { Small, Tall, Large, Person };                     // the preview: above the rows, instead of them, over the whole page, of an agent
float Eased(float seconds, const Way& way) { return look.motion && seconds < way.seconds ? way.curve(unit(seconds / way.seconds)) : 1; }
bool Same(Pick a, Pick b) { return a.weapon == b.weapon && a.skin == b.skin; }
bool Shoots(const Weapon& w) { return w.kind == Kind::Gun || w.kind == Kind::Pistol; }
const Shape* const groupShapes[]{&shape::bayonet, &shape::pistol, &shape::smg, &shape::rifle, &shape::sniper, &shape::shotgun};
constexpr float groupSizes[]{59.3f, 25.3f, 35.7f, 48.2f, 73.9f, 66.1f};            // their widths in the titles

// The figure of an agent stands above the words: those below a model take more room
struct Stand { float size, x, y; };
const Stand& StandOf(const Fighter& f) {
    static constexpr Stand model{.904f, 6, 2.2f}, other{.9525f, 2, -6};
    return f.model ? model : other;
}

// At most so many letters; the limit of Canvas::Field counts bytes and would cut a cyrillic one in two
void Shorten(ImGuiID field, std::string& text, int letters) {
    const char* end = text.c_str();
    for (int i = 0; i < letters && *end; i++) {
        unsigned letter;
        end += ImTextCharFromUtf8(&letter, end, nullptr);
    }
    if (!*end) return;
    text.resize(size_t(end - text.c_str()));
    ImGui::PushID(int(field));
    if (ImGuiInputTextState* typed = ImGui::GetInputTextState(ImGui::GetID("##field"))) typed->ReloadUserBufAndKeepSelection();
    ImGui::PopID();
}

std::string Skinned(int n) {
    const int last = n % 10, two = n % 100;
    return Format("%d %s", n, last == 1 && two != 11 ? "скин" : last >= 2 && last <= 4 && (two < 12 || two > 14) ? "скина" : "скинов");
}
std::string Lower(std::string_view text) {          // Latin and Russian letters
    std::string out(text);
    for (size_t i = 0; i < out.size(); i++) {
        auto& a = reinterpret_cast<unsigned char&>(out[i]);
        if (a >= 'A' && a <= 'Z') a = static_cast<unsigned char>(a + 32);
        if (a != 0xd0 || i + 1 >= out.size()) continue;
        auto& b = reinterpret_cast<unsigned char&>(out[i + 1]);
        if (b >= 0x90 && b <= 0x9f) b = static_cast<unsigned char>(b + 0x20);
        else if (b >= 0xa0 && b <= 0xaf) a = 0xd1, b = static_cast<unsigned char>(b - 0x20);
        i++;
    }
    return out;
}
} // namespace

struct Skins::State {
    Gpu own;                                // the same device for the scenes: it lives as long as they are being made
    Context* ctx = nullptr;
    Collection all;
    Gallery gallery;
    Hands hands;
    fluensia::Figure figure;
    Armory armory;                          // behind the scenes it makes the shaders for
    bool atOnce = false, scripted = false;  // nothing is loaded bit by bit; a script drives the page: it waits for the shaders
    int side = 0;
    // the page, the one that was left; seconds since the change, since the whole page was opened from the sidebar
    Place here, before;
    float since = 9, opened = 9;
    std::array<float, 4> rowStart{};        // seconds after a change of the page: when a row of cards begins to come
    // for comparisons: how the next page comes; its rows, its first picture and the time between two of them, and how late all of it is
    std::array<float, 4> nextRows = std::to_array(skins::motion::rowFirst);
    std::pair<float, float> nextPictures{skins::motion::pictureFirst, skins::motion::pictureEvery};
    float late = 0;
    bool opening = false;                   // the parts come in because the whole page was opened, not because it was changed
    int cards = 0, row = -1, inRow = 0;     // of the cards drawn in this frame, they come in one after another: all, rows, in the last row
    float rowTop = 0;
    float offset = 0, top = 0;              // of the left column: asked for by a script, now
    bool jump = false;
    // the preview
    Pick shown, faded;                      // what is in it, what was in it before
    float titled = 9;                       // seconds since then
    bool chosen = false;                    // by a click: it stays when the page is left
    bool worn = true;                       // what the button says
    int agent = -1;                         // instead of a weapon; -1: a weapon is shown
    int person = -1;                        // the agent that is seen: he goes before the next one comes
    float personAge = 9, personGone = 0, personLoads = skins::motion::personWait, yaw = 0;
    int titledAgent = -1, fadedAgent = -1;
    float agentTitled = 9;
    bool turning = true;                    // "Вращение"
    bool rowsOpen = true, large = false;
    View column = View::Small, columnBefore = View::Small, drawn = View::Small;     // drawn: what the picture of the hands is made for
    float columnAge = 9, largeAge = 9;
    Target kept;                            // the last picture of the view that is left
    float keptSeen = 0, paused = 0, moved = 0;
    int stickerTab = 0;
    bool sleeves = false;                   // of the arms
    std::string search, agentSearch;
    Row filters[3];
    Row agentOrder;
    Group agentRows;
    Row track = Link(&icon::stattrak, "StatTrak", 0, {"Нет", "Растёт", "Постоянный"});

    State();
    Pick Worn(int w) const { return {w, w < 0 ? -1 : all.worn[side][size_t(w)]}; }
    const Weapon& Of(int w) const { return all.weapons[size_t(w)]; }
    const Skin* SkinOf(Pick p) const { return p.weapon >= 0 && p.skin >= 0 ? &Of(p.weapon).skins[size_t(p.skin)] : nullptr; }
    const Shape* SilhouetteOf(int w) const;
    void Depict(CardFace& f, Pick p);       // the picture of a weapon with a skin, -1: as it comes

    void Begin(Place to);                                   // another page or the other side: the parts come in anew
    void Go(Place to);
    void Show(Pick p, bool byHand);
    void WearShown();
    bool IsWorn() const;
    bool Dressed(int who) const {           // both are put on at the same time: the figure of the game and its agent
        const bool game = all.agents[size_t(all.figure[side])].game;
        return all.agents[size_t(who)].model ? all.figure[side] == who : game && all.agent[side] == who;
    }

    // how the parts come in
    Coming Opening(float start) const { return opening ? Coming{opened - start, true, Eased(opened, {skins::motion::pageIn, ease::cssOut})} : Coming{9}; }
    Coming Rows() const { return opening ? Opening(0) : Coming{since - skins::motion::filterFirst}; }          // the rows of a filter
    Coming Card(float y) {
        if (opening) return Opening(skins::motion::partFirst + skins::motion::partEvery * float(cards++));
        if (y != rowTop) rowTop = y, row++, inRow = 0;
        const int r = std::min(row, int(rowStart.size()) - 1);
        return {since - rowStart[size_t(r)] - (r + 1 < int(rowStart.size()) ? skins::motion::cardEvery * float(inRow++) : 0)};
    }
    float Plain() const { return opening ? 1 : Eased(since - skins::motion::later, skins::motion::crumb); }          // opacity of titles and search fields
    bool InView(float y) const { return y + cardH + 8 > top + viewTop && y - 8 < top + viewBottom; }
    CardHit DrawCard(const Canvas& c, ImGuiID id, int n, float firstY, const CardFace& f);

    std::vector<std::pair<std::string_view, Place>> WayTo(Place p) const;
    void DrawWay(const Canvas& c, Place p);
    void Head(const Canvas& c);
    // The left column. parts: false: only its titles and rows, they fade when the page is left
    void Left(const Canvas& c);
    float Content(const Canvas& c, Place p, bool parts);
    float Overview(const Canvas& c, bool parts);
    float Models(const Canvas& c, const std::vector<int>& models, bool parts);
    float SkinPage(const Canvas& c, int weapon, bool parts);
    float AgentPage(const Canvas& c, bool parts);
    float SearchField(const Canvas& c, float y, float w, std::string& text, const char* hint);
    void OpenWeapons(const Canvas& c, ImGuiID id, Box b);

    void Render(const Canvas& c);
    void Right(const Canvas& c);
    void Column(const Canvas& c, View v);
    void Grid(const Canvas& c, Box b, float x, float y);
    void DrawPerson(const Canvas& c);
    void Preview(const Canvas& pane, Box b, View v);
    void Title(const Canvas& c, Box b, Pick p);
    void Slots(const Canvas& c, Box b);
    void OpenSlot(const Canvas& c, ImGuiID id, Box b, int n);
    void Details(const Canvas& c);
    void Person(const Canvas& c);
    void WearButton(const Canvas& c);
};

Skins::State::State() {
    filters[0] = Leads(&icon::grid4, "Оружие", "");
    filters[0].open = [this](const Canvas& c, ImGuiID id, Box b) { OpenWeapons(c, id, b); };
    filters[1] = Link(&icon::diamond, "Редкость", 0, {"Любая"});
    for (int i = rGrey; i < rarityCount; i++) filters[1].options.push_back(rarities[i].name);
    filters[2] = Link(&icon::sort, "Порядок", 0, {"От А до Я", "От Я до А", "Сначала редкие", "Сначала обычные"});
    agentOrder = Select(nullptr, "", 0, {"От А до Я", "От Я до А", "Сначала редкие"});
    agentRows.title = "Агент";
    agentRows.tools = {&icon::folderOpen};
    agentRows.rows = {Link(&icon::person, "Chams модели", 0, {"Выкл", "Плоский", "Металл", "Стекло", "Контур"}).Tint(hex(0xA58BFF)).Rest(),
                      Link(&icon::brush, "Chams рук", 1, {"Выкл", "Плоский", "Металл", "Стекло", "Контур"}).Tint(hex(0x6E9DFF)),
                      Link(&icon::mic, "Набор радио-голосов", 0, {"Стандартный", "Спецназ", "Повстанцы", "Наёмники"}), Toggle(&icon::scissors, "Без рукавов"),
                      Link(&icon::medal, "Медаль", 1, {"Нет", "Служба 2026", "Служба 2025", "Ветеран", "Турнир"}),
                      Link(&icon::music, "Музыкальный набор", 0, {"Стандартный", "Полночь", "Неон", "Прибой"})};
    shown = faded = Worn(all.knife[0]);
}
const Shape* Skins::State::SilhouetteOf(int w) const {
    for (const auto& side_ : all.groups)
        for (const auto& g : side_) if (std::ranges::find(g.weapons, w) != g.weapons.end()) return groupShapes[g.picture];
    return groupShapes[0];
}
void Skins::State::Depict(CardFace& f, Pick p) {
    const Weapon& w = Of(p.weapon);
    if (w.kind == Kind::Gloves) f.picture = Picture(Art::Skin, PictureOf(Art::Skin, p.skin < 0 ? w.name : w.name + " | " + w.skins[size_t(p.skin)].name));
    else f.silhouette = SilhouetteOf(p.weapon), f.picture = gallery.Get(all, p, f.loaded);
}
void Skins::State::Begin(Place to) {
    before = here, here = to, since = -std::exchange(late, 0.f), large = false;
    rowStart = std::exchange(nextRows, std::to_array(skins::motion::rowFirst));
    const auto [first, every] = std::exchange(nextPictures, {skins::motion::pictureFirst, skins::motion::pictureEvery});
    if (to.level == Level::Weapon) gallery.Forget(first, every);
    else gallery.Forget(0, 0);                          // the pictures of the other pages are ready
}
void Skins::State::Go(Place to) {
    if (to == here) return;
    Begin(to);
    search.clear(), agentSearch.clear();
    if (to.level == Level::Overview) {
        if (agent < 0 && !chosen && shown.skin != Worn(shown.weapon).skin) Show(Worn(all.knife[side]), false);
        return;
    }
    if (to.level == Level::Weapon) {
        const Pick dressed = Worn(to.weapon);
        Show(dressed.skin >= 0 || Of(to.weapon).skins.empty() ? dressed : Pick{to.weapon, 0}, false);
    } else if (before.level == Level::Weapon && before.weapon == shown.weapon && agent < 0 && Of(shown.weapon).kind == (to.level == Level::Gloves ? Kind::Gloves : Kind::Knife) && to.level != Level::Agents) {
        // back from one of its models: the preview keeps what was looked at
    } else Show(Worn(to.level == Level::Gloves ? all.glove[side] : all.knife[side]), false);
    if (to.level == Level::Agents) agent = all.figure[side];
}
void Skins::State::Show(Pick p, bool byHand) {
    if (!Same(p, shown)) faded = shown, shown = p, titled = byHand ? 0 : since - skins::motion::later;
    chosen = byHand, agent = -1;
}
bool Skins::State::IsWorn() const {
    if (agent >= 0) return Dressed(agent);
    if (Worn(shown.weapon).skin != shown.skin) return false;
    const Kind kind = Of(shown.weapon).kind;
    return kind == Kind::Knife ? all.knife[side] == shown.weapon : kind == Kind::Gloves ? all.glove[side] == shown.weapon : true;
}
void Skins::State::WearShown() {
    if (agent >= 0) {
        if (all.agents[size_t(agent)].model) all.figure[side] = agent;
        else all.agent[side] = agent, all.figure[side] = int(std::ranges::find(all.agents, true, &Fighter::game) - all.agents.begin());
        return;
    }
    const int w = shown.weapon;
    all.worn[side][size_t(w)] = shown.skin;
    if (Of(w).kind == Kind::Knife) all.knife[side] = w;
    if (Of(w).kind == Kind::Gloves) all.glove[side] = w;
}

// ---------------------------------------------------------------- head line
std::vector<std::pair<std::string_view, Place>> Skins::State::WayTo(Place p) const {
    std::vector<std::pair<std::string_view, Place>> way{{Word("Скины"), {}}};
    const Kind kind = p.level == Level::Weapon ? Of(p.weapon).kind : Kind::Gun;
    if (p.level == Level::Knives || kind == Kind::Knife) way.push_back({Word("Нож"), {Level::Knives}});
    if (p.level == Level::Gloves || kind == Kind::Gloves) way.push_back({Word("Перчатки"), {Level::Gloves}});
    if (p.level == Level::Agents) way.push_back({Word("Агент"), p});
    if (p.level == Level::Weapon) way.push_back({Of(p.weapon).name, p});
    return way;
}
void Skins::State::DrawWay(const Canvas& c, Place p) {
    float x = gridX;
    const auto way = WayTo(p);
    const Place* clicked = nullptr;
    for (int i = 0; i < int(way.size()); i++) {
        const auto& [text, to] = way[size_t(i)];
        const bool last = i + 1 == int(way.size());
        if (i) c.Symbol(x + 14.9f, headY, icon::chevronRight, Ink(.32f), 20), x += 27.5f;
        const float w = c.Width(text, fTitle);
        const Box b{x - 4, headY - 14, w + 8, 28};
        const float over = c.Go(c.Id("way", i), !last && c.Hot(b) ? 1.f : 0.f, skins::motion::hover);
        c.Text(x, headY, text, Ink(last ? 1 : lerp(.6f, .85f, over)), fTitle);
        if (!last && c.Click(c.Id("go", i), b)) clicked = &to;
        x += w;
    }
    if (clicked) Go(*clicked);
}
void Skins::State::Head(const Canvas& c) {
    const bool deep = here.level != Level::Overview, wasDeep = before.level != Level::Overview;
    const float t = opening || before == here ? 1 : Eased(since - skins::motion::later, skins::motion::crumb);
    if (t < 1) DrawWay(c.In("old way").Dead().Fade(1 - t), before);
    DrawWay(c.Fade(t), here);
    static constexpr const char* sides[]{"T", "CT"};
    static constexpr Box boxes[]{{878.3f, 15.8f, 32.4f, 28}, {916.7f, 15.8f, 41, 28}};
    for (int i = 0; i < 2; i++) {
        const Box& b = boxes[i];
        if (c.Click(c.Id("side", i), b) && side != i) {
            side = i;
            Begin(here);
            if (here.level == Level::Agents) agent = all.figure[side];
            else if (here.level != Level::Weapon) Show(Worn(all.knife[side]), false);
        }
        const float on = c.Go(c.Id("side on", i), side == i ? 1.f : 0.f, skins::motion::hover), over = c.Go(c.Id("side over", i), c.Hot(b) ? 1.f : 0.f, skins::motion::hover);
        c.Fill(b, mix(Ink(.055f + .04f * over), look.tone, on), -8);
        c.Text(b.Center().x, headY, sides[i], mix(Ink(lerp(.6f, .9f, over)), look.ink, on), fRow, .5f);
    }
    const float there = lerp(float(wasDeep), float(deep), t);
    if (there <= 0) return;
    const Canvas k = c.Fade(there).Dead(!deep);
    const Box b{755.6f, 15.8f, 116.7f, 28};
    CardPane(k, b, -8);
    const float over = k.Go(k.Id("all"), k.Hot(b) ? 1.f : 0.f, skins::motion::hover);
    k.Fill(b, Ink(.05f * over), -8);
    k.Symbol(774.6f, headY - .1f, icon::grid4, Ink(lerp(.55f, .9f, over)), 18);
    k.Text(787.3f, headY, Word("Все оружие"), Ink(lerp(.6f, .9f, over)), fRow);
    if (k.Click(k.Id("to all"), b)) Go({});
}

// ---------------------------------------------------------------- left column
CardHit Skins::State::DrawCard(const Canvas& c, ImGuiID id, int n, float firstY, const CardFace& f) {
    const float x = gridX + cardStepX * float(n % 3), y = firstY + cardStepY * float(n / 3);
    const Arrive a(c, {x, y, cardW, cardH}, Card(y));
    if (a.Hidden()) return CardHit::None;
    CardFace face = f;
    face.back = n % 3 ? .75f : 0;          // the second and the third column stand on whole pixels there
    return SkinCard(a, id, x, y, face);
}
float Skins::State::Overview(const Canvas& c, bool parts) {
    float y = firstRow;
    int id = 0;
    for (const auto& g : all.groups[side]) {
        const float at = y - titleGap + .1f;
        if (at > top + viewTop - 20 && at < top + viewBottom + 20) {
            const Shape& s = *groupShapes[g.picture];
            const float w = groupSizes[g.picture];
            const Arrive a(c, {gridX, at - 10, gridW, 20}, Opening(skins::motion::partEvery * float(cards)));
            const Canvas k = a.Fade(parts ? Plain() : 1);
            if (!a.Hidden()) k.Symbol(gridX + 14 + w / 2, at + 1, s, Ink(.6f), w), k.Text(gridX + 14 + w + 6.5f, at, Word(g.title), Ink(.6f), fGroup);
        }
        for (int i = 0; parts && i < int(g.weapons.size()); i++, id++) {
            if (!InView(y + cardStepY * float(i / 3))) continue;
            const int slot = g.picture == 0 ? i : 9;
            CardFace f;
            f.wears = false, f.opens = true;
            if (slot == 2) {
                const Fighter& a = all.agents[size_t(all.AgentOf(side))];
                f.badge = Word(a.badge), f.name = a.name, f.rarity = a.rarity, f.chosen = agent >= 0;
                f.picture = Picture(Art::Agent, PictureOf(Art::Agent, a.name));
                if (DrawCard(c, c.Id("tile", id), i, y, f) == CardHit::Open) Go({Level::Agents});
                continue;
            }
            const int w = slot == 0 ? all.knife[side] : slot == 1 ? all.glove[side] : g.weapons[size_t(i)];
            const Pick p = Worn(w);
            const Skin* skin = SkinOf(p);
            f.badge = Of(w).name, f.stock = !skin, f.name = skin ? std::string_view(skin->name) : Word("Стандартный");
            if (skin) f.rarity = skin->rarity, Depict(f, p);
            f.chosen = agent < 0 && Same(shown, p);
            if (DrawCard(c, c.Id("tile", id), i, y, f) == CardHit::Open) Go(slot == 0 ? Place{Level::Knives} : slot == 1 ? Place{Level::Gloves} : Place{Level::Weapon, w});
        }
        y += cardStepY * float((int(g.weapons.size()) + 2) / 3) + groupStep;
    }
    return y - groupStep;
}
float Skins::State::Models(const Canvas& c, const std::vector<int>& models, bool parts) {
    c.Text(gridX + 14, 68.7f, Word("Модели"), Ink(.6f * (parts ? Plain() : 1)), fGroup);
    for (int i = 0; parts && i < int(models.size()); i++) {
        if (!InView(firstRow + cardStepY * float(i / 3))) continue;
        const int w = models[size_t(i)];
        const std::string count = Skinned(int(Of(w).skins.size()));
        CardFace f;
        Depict(f, {w, -1});
        f.badge = count, f.name = Of(w).name, f.rarity = rRed, f.wears = false, f.opens = true, f.chosen = w == shown.weapon;
        if (DrawCard(c, c.Id("model", i), i, firstRow, f) == CardHit::Open) Go({Level::Weapon, w});
    }
    return firstRow + cardStepY * float((int(models.size()) + 2) / 3);
}
float Skins::State::SearchField(const Canvas& c, float y, float w, std::string& text, const char* hint) {
    const Box b{gridX, y, w, searchH};
    const float over = c.Go(c.Id("search over"), c.Hot(b) ? 1.f : 0.f, skins::motion::hover);
    c.Fill(b, Ink(.08f + .02f * over), -8);
    c.Symbol(gridX + 19.6f, y + 16, icon::search, Ink(.52f), 19);
    c.Field(c.Id("search"), {gridX + 36, y, w - 72, searchH}, text, Word(hint), Ink(1), Ink(.6f), fRow);
    const float typed = c.Go(c.Id("typed"), text.empty() ? 0.f : 1.f, skins::motion::hover);
    if (typed > 0 && IconButton(c.Fade(typed), c.Id("clear"), b.Right() - 18, y + 16, icon::close)) text.clear();
    return y + searchH;
}
void Skins::State::OpenWeapons(const Canvas& c, ImGuiID id, Box b) {
    std::vector<int> list;
    const auto add = [&](int w) { if (w >= 0 && Shoots(Of(w)) && !Of(w).skins.empty() && std::ranges::find(list, w) == list.end()) list.push_back(w); };
    for (const auto& g : all.groups[side]) for (int w : g.weapons) add(w);
    for (int w = 0; w < int(all.weapons.size()); w++) add(w);
    list.insert(list.end(), all.knives.begin(), all.knives.end());
    constexpr float line = 30, high = 10 * line;
    const ImGuiID roll = sub(id, 77);
    const auto at = std::ranges::find(list, here.weapon);
    c.ScrollTo(roll, std::clamp(line * (float(at - list.begin()) - 4), 0.f, line * float(list.size()) - high));
    OpenUnder(c, id, b, linkW, high + 2 * optionPad, [this, list, roll](Canvas& p, Popup& me) {
        const Clip k(p, {0, optionPad, linkW, high});
        const float shift = k.Scroll(roll, {0, optionPad, linkW, high}, line * float(list.size()), 60);
        for (int i = 0; i < int(list.size()); i++) {
            const Box l{optionPad, optionPad + line * float(i) - shift, linkW - 2 * optionPad, line};
            if (l.Bottom() < 0 || l.y > high + 2 * optionPad) continue;
            const bool on = list[size_t(i)] == here.weapon;
            const float over = k.Go(k.Id("over", i), k.Hot(l) ? 1.f : 0.f, skins::motion::hover);
            k.Fill(l, Ink(.05f * over), -8);
            k.Text(29.8f, l.Center().y, Of(list[size_t(i)]).name, Ink(on ? 1 : lerp(.6f, 1, over)), fRow);
            if (on) k.Symbol(15, l.Center().y, icon::check, Ink(1), 20);
            if (k.Click(k.Id("pick", i), l)) me.open = false, Go({Level::Weapon, list[size_t(i)]});
        }
    });
}
float Skins::State::SkinPage(const Canvas& stage, int weapon, bool parts) {
    const Weapon& w = Of(weapon);
    const Canvas c = stage.Fade(parts ? Plain() : 1);
    // the rows go with the cards; the title of the collection and the search field fade
    if (parts) if (const Arrive a(stage, {gridX, filterY - 26, gridW, 154}, Rows()); !a.Hidden()) {
        a.Text(gridX + 14, 68.7f, Word("Фильтр"), Ink(.6f), fGroup);
        CardBox(a, {gridX, filterY, gridW, 128});
        filters[0].text = w.name;
        for (int i = 0; i < 3; i++) {
            if (i) Divider(a, gridX + 14, filterY + 4 + rowH * float(i), gridW - 28);
            DrawRow(a, a.Id("filter", i), gridX, filterY + 4 + rowH * (float(i) + .5f), gridW, filters[i]);
        }
    }
    c.Text(gridX + 14, 241, Word("Коллекция"), Ink(.6f), fGroup);
    SearchField(c, searchY, gridW, search, "Поиск по названию");
    if (!parts) return 0;
    std::vector<int> order;
    const std::string wanted = Lower(search);
    for (int i = 0; i < int(w.skins.size()); i++)
        if ((wanted.empty() || Lower(w.skins[size_t(i)].name).find(wanted) != std::string::npos) && (!filters[1].choice || w.skins[size_t(i)].rarity == filters[1].choice)) order.push_back(i);
    if (filters[2].choice == 1) std::reverse(order.begin(), order.end());
    if (filters[2].choice > 1) std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
        const int x = w.skins[size_t(a)].rarity, y = w.skins[size_t(b)].rarity;
        return filters[2].choice == 2 ? x > y : x < y;
    });
    for (int n = 0; n < int(order.size()); n++) {
        if (!InView(skinRow + cardStepY * float(n / 3))) continue;
        const int i = order[size_t(n)];
        const Skin& s = w.skins[size_t(i)];
        CardFace f;
        f.badge = w.name, f.name = s.name, f.rarity = s.rarity, f.worn = Worn(weapon).skin == i, f.chosen = Same(shown, {weapon, i});
        Depict(f, {weapon, i});
        const CardHit hit = DrawCard(stage, stage.Id("skin", i), n, skinRow, f);
        if (hit != CardHit::None) Show({weapon, i}, true);
        if (hit == CardHit::Wear) WearShown();
    }
    if (order.empty()) c.Text(gridX + gridW / 2, skinRow + 40, Word("Ничего не найдено"), Ink(.5f), fRow, .5f);
    return skinRow + cardStepY * float((int(order.size()) + 2) / 3);
}
float Skins::State::AgentPage(const Canvas& stage, bool parts) {
    const Canvas c = stage.Fade(parts ? Plain() : 1);
    const float high = 2 * cardPad + rowH * float(agentRows.rows.size());
    if (parts) if (const Arrive a(stage, {gridX, 59, gridW, high + 26}, Rows()); !a.Hidden()) DrawGroup(a, gridX, 85, agentRows);
    float y = 85 + high;
    if (agentRows.tool == 0) agentSearch.clear(), agentOrder.choice = 0;
    const auto list = [&](const std::vector<int>& those, float first) {
        for (int n = 0; parts && n < int(those.size()); n++) {
            if (!InView(first + cardStepY * float(n / 3))) continue;
            const int i = those[size_t(n)];
            const Fighter& a = all.agents[size_t(i)];
            CardFace f;
            f.badge = Word(a.badge), f.name = a.name, f.rarity = a.rarity, f.worn = Dressed(i), f.person = true;
            f.chosen = agent == i || (!a.model && all.agent[side] == i && all.agents[size_t(agent)].model);
            f.picture = Picture(Art::Agent, PictureOf(Art::Agent, a.name));
            const CardHit hit = DrawCard(stage, stage.Id("agent", i), n, first, f);
            if (hit != CardHit::None) agent = i;
            if (hit == CardHit::Wear) WearShown();
        }
        return first + cardStepY * float((int(those.size()) + 2) / 3);
    };
    std::vector<int> models, rest;
    const std::string wanted = Lower(agentSearch);
    for (int i = 0; i < int(all.agents.size()); i++) {
        if (all.agents[size_t(i)].model) models.push_back(i);
        else if (wanted.empty() || Lower(all.agents[size_t(i)].name).find(wanted) != std::string::npos) rest.push_back(i);
    }
    if (agentOrder.choice == 1) std::reverse(rest.begin(), rest.end());
    if (agentOrder.choice == 2) std::stable_sort(rest.begin(), rest.end(), [&](int a, int b) { return all.agents[size_t(a)].rarity > all.agents[size_t(b)].rarity; });
    y += 28.5f;
    c.Text(gridX + 14, y, Word("Модель"), Ink(.6f), fGroup);
    y = list(models, y + titleGap) + 27.9f;
    c.Text(gridX + 14, y, Word("Коллекция"), Ink(.6f), fGroup);
    SearchField(c, y + 16.4f, 192, agentSearch, "Поиск");
    SelectBox(c, c.Id("order"), gridX + gridW, y + 32.4f, agentOrder);
    if (rest.empty()) c.Text(gridX + gridW / 2, y + 111, Word("Ничего не найдено"), Ink(.5f), fRow, .5f);
    return list(rest, y + 71);
}
float Skins::State::Content(const Canvas& c, Place p, bool parts) {
    switch (p.level) {
    case Level::Knives: return Models(c, all.knives, parts);
    case Level::Gloves: return Models(c, all.gloves, parts);
    case Level::Weapon: return SkinPage(c, p.weapon, parts);
    case Level::Agents: return AgentPage(c, parts);
    default: return Overview(c, parts);
    }
}
void Skins::State::Left(const Canvas& c) {
    const Box view{208, viewTop, 392, viewBottom - viewTop};
    const Clip in(c, view);
    const ImGuiID id = c.Id("left");
    top = in.Scroll(id, view, in.Get(sub(id, 7)) - view.y);
    cards = 0, row = -1, rowTop = -1e9f;
    const Canvas k = in.At(0, -top);
    // the cards of the old page are gone at once, its titles and rows fade
    if (const float t = Eased(since - skins::motion::later, skins::motion::crumb); t < 1 && !opening && !(before == here)) Content(k.In("old page").Dead().Fade(1 - t), before, false);
    const float end = Content(k.In(int(here.level) * 100 + here.weapon), here, true);
    in.Set(sub(id, 7), end + 4);
}

// ---------------------------------------------------------------- right column
// The picture of this frame: the hands with the weapon or the agent. There is one picture, so the view that is left keeps a copy
void Skins::State::Render(const Canvas& c) {
    const float dt = c.ctx->dt;
    const View now = large ? View::Large : column;
    if (now != drawn) {
        if (drawn != View::Person && now != View::Person) keptSeen = hands.Keep(kept) ? hands.Seen() : 0;
        if (now == View::Large) paused = hands.At() + skins::motion::enlarge.seconds, hands.Again();
        else if (drawn == View::Large) hands.Resume(paused);
        else if (drawn == View::Person) hands.Again();
        drawn = now;
    }
    if (now == View::Person) {
        personAge += dt;
        personGone = person != agent ? personGone + dt : 0;
        if (person != agent && (person < 0 || personGone > personLoads || atOnce)) person = agent, personAge = atOnce || person < 0 ? 9.f : 0, personGone = 0, yaw = 0, personLoads = skins::motion::personWait;
        const Fighter& a = all.agents[size_t(person)];
        if (a.model && turning) yaw += dt * 15 * pi / 180;
        if (personGone > skins::motion::personOut) return;
        fluensia::Figure::Paint paint;
        const Row &body = agentRows.rows[0], &arms = agentRows.rows[1];
        if (body.choice) paint.body = body.paint.First(), paint.material = body.choice - 1;
        if (arms.choice != 1) paint.hands = arms.choice ? arms.paint.First() : 0;
        figure.Draw(UINT(tall.w * c.z), UINT(fluensia::Figure::h * StandOf(a).size * c.z), AgentNamed(a.game ? all.agents[size_t(all.agent[side])].name : a.name), yaw, float(c.ctx->clock), paint);
        return;
    }
    if (!armory.Ready(scripted)) return;
    const Box b = now == View::Large ? skins::large : now == View::Tall ? tall : preview;
    const Weapon& w = Of(shown.weapon);
    const Skin* gloves = SkinOf(w.kind == Kind::Gloves ? shown : Worn(all.glove[side]));
    hands.Wear(gloves ? &gloves->finish : nullptr);
    hands.sleeves = (sleeves || side == 1) && !agentRows.rows[3].on;
    hands.Take(shown), hands.Step(all, dt, atOnce);
    hands.Draw(all, UINT(b.w * c.z), UINT(b.h * c.z), now == View::Large && w.kind == Kind::Knife ? .18f : 0);
}
void Skins::State::Grid(const Canvas& c, Box b, float x, float y) {
    for (float v = y; v < b.h; v += 12)
        for (float u = x; u < b.w; u += 12) c.Fill({b.x + u - .63f, b.y + v - .63f, 1.26f, 1.26f}, Ink(.05f));
}
void Skins::State::Title(const Canvas& c, Box b, Pick p) {
    const Weapon& w = Of(p.weapon);
    const Skin* skin = SkinOf(p);
    const RarityLook& tone = rarities[skin ? skin->rarity : rStock];
    const float left = b.x + 14, y = b.y + 24.3f;
    float x = left + c.Text(left, y, w.name, Ink(1), sHead) + 9.4f;
    c.Fill({x - .6f, y - 6.8f, 1.2f, 14}, Ink(.4f));
    c.Text(x + 8.7f, y, skin ? std::string_view(skin->name) : Word("Стандартный"), Ink(1), sSkin);
    x = b.x + 13.7f + c.Text(b.x + 13.7f, y + 20.7f, skin ? std::string_view(skin->source) : Word("Базовый набор"), Ink(.6f), sSub) + 5.8f;
    c.Fill({x, y + 16.6f, 8.7f, 8.7f}, tone.mark, -2.5f);
    c.Text(x + 12.3f, y + 20.7f, Word(tone.name), Ink(.6f), sSub);
}
void Skins::State::DrawPerson(const Canvas& c) {
    if (person < 0) return;
    const Stand& s = StandOf(all.agents[size_t(person)]);
    c.Picture(figure.Picture(), {tall.x + s.x, tall.y + s.y, tall.w, fluensia::Figure::h * s.size});
}
void Skins::State::Preview(const Canvas& pane, Box b, View v) {
    const bool big = v == View::Large;
    const Weapon& w = Of(shown.weapon);
    const Skin* skin = SkinOf(shown);
    const float t = Eased(titled, w.name == Of(faded.weapon).name ? skins::motion::title : skins::motion::crumb);
    CardPane(pane, b, -14);
    pane.Begin();
    if (big) Grid(pane, b, 10, 6.3f);
    else Grid(pane, b, 8, v == View::Tall ? 7.5f : 11.85f);
    // after an agent the pane has its new size at once; he and what belongs to the weapon fade into each other
    const float come = !big && columnBefore == View::Person ? Eased(columnAge, skins::motion::column) : 1;
    if (come < 1) DrawPerson(pane.Fade(1 - come));
    const Canvas c = pane.Fade(come);
    const bool old = v != drawn && drawn != View::Person;
    const ImTextureID picture = old ? reinterpret_cast<ImTextureID>(kept.picture.Get()) : hands.Picture();
    if (const float seen = old ? keptSeen : hands.Seen(); picture && seen > 0) c.Fade(seen).Picture(picture, b);
    const float dark = std::min(b.h * .21f, 80.f);
    c.Gradient({b.x, b.Bottom() - dark, b.w, dark}, hex(0, 0), hex(0, .75f), 0, 0, 1);
    pane.End({.box = b, .radius = -14});
    if (t < 1) Title(c.Fade(1 - t), b, faded);
    Title(c.Fade(t), b, shown);

    struct Tool { const Shape* icon; int what; };
    static constexpr int count[]{5, 4};
    static const Tool tools[2][5]{{{&icon::gear, 0}, {&icon::rotateSquare, 1}, {&shape::loupe, 2}, {&icon::expand, 3}, {&icon::users3, 4}}, {{&icon::rotateSquare, 1}, {&shape::loupe, 2}, {&icon::xCircle, 3}, {&icon::users3, 4}}};
    for (int i = 0; i < count[big]; i++) {
        const auto& [shape, what] = tools[big][i];
        const bool on = what == 0 ? rowsOpen : what == 1 ? hands.alone : what == 2 ? hands.Zoomed() : what == 4 && sleeves;
        const float lit = c.Go(c.Id("tool on", what), on ? 1.f : 0.f, skins::motion::hover);
        if (!IconButton(c, c.Id("tool", what), b.x + 26 + 28 * float(i), b.Bottom() - 27, *shape, lerp(.6f, 1, lit), 20, 24, .10f * lit)) continue;
        if (what == 0) rowsOpen = !rowsOpen;
        if (what == 1) hands.alone = !hands.alone, hands.Rest();
        if (what == 2) hands.ZoomStep();
        if (what == 3) large = !large;
        if (what == 4) sleeves = !sleeves;
    }
    if (const float guns = lerp(float(Shoots(Of(faded.weapon))), float(Shoots(w)), t); guns > 0) Slots(c.Fade(guns).Dead(!Shoots(w)), b);

    // dragged it turns, the wheel brings it nearer; a click on the enlarged view closes it
    const ImGuiID hold = c.Id("turn");
    if (c.Drag(hold, b)) {
        const ImVec2 d = ImGui::GetIO().MouseDelta;
        moved = ImGui::IsMouseClicked(0) ? 0 : moved + std::abs(d.x) + std::abs(d.y);
        hands.Turn(d.x / c.z / b.h * 2.4f, d.y / c.z / b.h * 1.8f);
    } else if (c.ctx->dropped == hold) {
        hands.Rest();
        if (big && moved < 4) large = false;
    }
    if (c.ctx->wheel != 0 && c.Hot(b)) hands.Zoom(c.ctx->wheel), c.ctx->wheel = 0;
    if (big && c.live && ImGui::IsKeyPressed(ImGuiKey_Escape, false)) large = false;

    const Skin* last = SkinOf(faded);
    if (t < 1) RarityLine(c.Fade(1 - t), b, -14, rarities[last ? last->rarity : rStock].mark);
    RarityLine(c.Fade(t), b, -14, rarities[skin ? skin->rarity : rStock].mark);
}
void Skins::State::Slots(const Canvas& c, Box b) {
    const float right = b.Right() - 14;
    static constexpr const char* tabs[]{"Наклейки", "Брелок"};
    float x = right;
    for (int i = 2; i-- > 0;) {
        const float w = c.Width(Word(tabs[i]), sTab);
        const Box hit{x - w - 5, b.Bottom() - 66, w + 10, 20};
        const float on = c.Go(c.Id("tab on", i), stickerTab == i ? 1.f : 0.f, skins::motion::hover), over = c.Go(c.Id("tab over", i), c.Hot(hit) ? 1.f : 0.f, skins::motion::hover);
        c.Text(x, b.Bottom() - 56, Word(tabs[i]), Ink(lerp(lerp(.36f, .6f, over), 1, on)), sTab, 1);
        if (c.Click(c.Id("tab", i), hit)) stickerTab = i;
        x -= w + 10.3f;
    }
    Dress& d = all.Wear(shown);
    const float charms = c.Go(c.Id("charms"), stickerTab ? 1.f : 0.f, skins::motion::title);
    for (int i = 0; i < 5; i++) {
        const Box slot{right - 156 + 32 * float(i), b.Bottom() - 42.3f, 28, 28};
        if (charms < 1) {
            const Canvas k = c.Fade(1 - charms).Dead(stickerTab != 0);
            if (Slot(k, k.Id("sticker", i), slot, d.stickers[size_t(i)] < 0 ? 0 : Picture(Art::Sticker, d.stickers[size_t(i)]), 18)) OpenSlot(k, sub(k.Id("sticker", i), 9), slot, i);
        }
        if (charms > 0 && i == 4) {
            const Canvas k = c.Fade(charms).Dead(stickerTab == 0);
            if (Slot(k, k.Id("charm"), slot, d.charm < 0 ? 0 : gallery.Charm(d.charm), 26)) OpenSlot(k, sub(k.Id("charm"), 9), slot, -1);
        }
    }
}
void Skins::State::OpenSlot(const Canvas& c, ImGuiID id, Box b, int n) {
    constexpr float cell = 44;
    const int count = n < 0 ? charmCount : stickerCount;
    const Pick p = shown;
    OpenUnder(c, id, b, 3 * cell + 8, 2 * cell + 34, [this, p, n, count](Canvas& k, Popup& me) {
        Dress& d = all.Wear(p);
        int& now = n < 0 ? d.charm : d.stickers[size_t(n)];
        int named = now;
        for (int i = -1; i < count; i++) {
            const int at = i < 0 ? count : i;
            const Box place{4 + cell * float(at % 3), 4 + cell * float(at / 3), cell, cell}, in = place.Grow(-2);
            const bool here_ = k.Hot(place);
            const float over = k.Go(k.Id("over", i), here_ ? 1.f : 0.f, skins::motion::hover), on = k.Go(k.Id("on", i), now == i ? 1.f : 0.f, skins::motion::hover);
            k.Fill(in, Ink(.05f * over + .08f * on), -8);
            if (here_) named = i;
            if (i < 0) k.Symbol(in.Center().x, in.Center().y, icon::close, Ink(lerp(.5f, .9f, over)), 20);
            else if (const ImTextureID picture = n < 0 ? gallery.Charm(i) : Picture(Art::Sticker, i)) k.Picture(picture, Box::Around(in.Center(), 34, 34));
            if (k.Click(k.Id("pick", i), place)) now = i, d.hidden = d.hidden && n < 0, me.open = false;
        }
        k.Text(3 * cell / 2 + 4, 2 * cell + 18, Word(named < 0 ? "Пусто" : n < 0 ? charmNames[named] : stickerNames[named]), Ink(.6f), fSmall, .5f);
    });
}
void Skins::State::Details(const Canvas& stage) {
    const Clip c(stage, {rightX - 8, viewTop, rightW + 16, detailsEnd - viewTop});
    CardPane(c, details, -14);
    Dress& d = all.Wear(shown);
    static const Shape* const icons[]{&icon::tag, &icon::hash, &icon::swatchbook, &icon::drop};
    static constexpr const char* labels[]{"Имя", "Сид", "Цвета", "Износ"};
    for (float y : rowLine) Divider(c, rightX + 14.7f, y, rightW - 29.4f);
    for (int i = 0; i < 4; i++) {
        c.Symbol(621.9f, rowY[i], *icons[i], Ink(.6f), 20);
        c.Text(640.2f, rowY[i], Word(labels[i]), Ink(1), fRow);
    }
    const float end = 950;
    const Canvas k = c.In(shown.weapon * 1000 + shown.skin);        // values of their own for every skin: nothing slides from one to the other
    // name
    const Box field{790, rowY[0] - 14, 160, 28};
    const float over = c.Go(c.Id("name over"), c.Hot(field) ? 1.f : 0.f, skins::motion::hover);
    c.Fill(field, Ink(.07f + .02f * over), -8);
    constexpr int letters = 20;
    if (k.Field(k.Id("name"), {field.x + 12, field.y, 98, field.h}, d.name, Word("Без имени"), Ink(1), Ink(.6f), fRow)) Shorten(k.Id("name"), d.name, letters);
    c.Text(end - 12, rowY[0] + .1f, Format("%d/%d", ImTextCountCharsFromUtf8(d.name.c_str(), nullptr), letters), Ink(.36f), fSmall, 1);
    // seed
    const Box dice{790, rowY[1] - 14, 28, 28};
    if (IconButton(c, c.Id("any seed"), dice.Center().x, rowY[1] + .3f, icon::refresh, .9f, 18, 28, .08f)) d.seed = 1 + (d.seed * 367 + 211) % 1000;
    c.Fill({822, rowY[1] - 14, 128, 28}, Ink(.07f), -8);
    for (int i = 0; i < 2; i++) {
        const Box b = Box::Around({i ? 936.f : 836.f, rowY[1]}, 20, 20);
        const float lit = c.Go(c.Id("step over", i), c.Hot(b) ? 1.f : 0.f, skins::motion::hover);
        c.Fill(b, Ink(.08f + .05f * lit), -6);
        const float mx = b.Center().x - .4f, my = b.Center().y - .3f;
        c.Line(mx - 3, my, mx + 3, my, Ink(lerp(.82f, 1, lit)), 1.1f);
        if (i) c.Line(mx, my - 3, mx, my + 3, Ink(lerp(.82f, 1, lit)), 1.1f);
        if (c.Click(c.Id("step", i), b)) d.seed = std::clamp(d.seed + (i ? 1 : -1), 0, 1000);
    }
    c.Text(886, rowY[1], Format("%d", d.seed), Ink(1), fRow, .5f);
    // colours
    for (int i = 0; i < 4; i++) {
        Paint& paint = d.paint[size_t(i)];
        const Pick p = shown;
        if (SwatchBox(k, k.Id("colour", i), 854 + 28 * float(i), rowY[2], paint)) OpenPicker(k, sub(k.Id("colour", i), 9), Box::Around({854 + 28 * float(i), rowY[2]}, 16, 16), paint, [this, p, i] { all.Wear(p).painted |= 1u << i; });
    }
    // wear
    const std::string number = Format("%.2f", double(d.wear));
    const float nw = c.Text(end, rowY[3], number, Ink(1), fRow, 1);
    c.Text(end - nw - .6f, rowY[3], std::string(Word(wearSteps[StepOf(d.wear)].name)) + " · ", Ink(.6f), fRow, 1);
    WearBar(k, k.Id("wear"), wearBar, d.wear);
    // StatTrak
    track.choice = d.track;
    DrawRow(c, k.Id("track"), rightX, rowY[4], rightW, track);
    d.track = track.choice;
}
void Skins::State::Person(const Canvas& c) {
    const Box& b = tall;
    if (titledAgent != agent && agent >= 0) fadedAgent = titledAgent, titledAgent = agent, agentTitled = titledAgent < 0 || fadedAgent < 0 ? 9.f : 0;
    const Fighter& a = all.agents[size_t(titledAgent)];
    CardPane(c, b, -14);
    c.Begin();
    Grid(c, b, 8, 7.5f);
    const float seen = personGone > 0 ? 1 - Eased(personGone, {skins::motion::personOut, ease::cssOut}) : unit(personAge / skins::motion::personIn);
    if (seen > 0) DrawPerson(c.Fade(seen));
    c.End({.box = b, .radius = -14});
    const float t = Eased(agentTitled, {.135f, ease::cssOut});
    const auto name = [&](const Canvas& k, const Fighter& f) {
        const float y = f.model ? 495.9f : 537;
        k.Text(b.x + 14, y, f.name, Ink(1), sHead);
        k.Text(b.x + 14, y + 21, f.model ? std::string(Word(f.badge)) + " · " + (side ? "CT" : "T") : f.badge, Ink(.6f), sSub);
        if (!f.model) return RarityLine(k, b, -14, rarities[f.rarity].mark);
        k.Text(b.x + 14, 560.5f, Word("Вращение"), Ink(.6f), fRow);
        Switch(k, c.Id("turning"), b.Right() - 14, 560.5f, turning);
    };
    if (t < 1) name(c.Dead().Fade(1 - t), all.agents[size_t(fadedAgent)]);
    name(c.Fade(t), a);
    const ImGuiID hold = c.Id("turn him");
    if (c.Drag(hold, b)) yaw += ImGui::GetIO().MouseDelta.x / c.z * .012f;
}
void Skins::State::WearButton(const Canvas& c) {
    if (titled >= 0) worn = IsWorn();                   // it follows a little later than the page, as the title does
    const float t = c.Go(c.Id("worn"), worn ? 1.f : 0.f, skins::motion::title), over = c.Go(c.Id("wear over"), !worn && c.Hot(button) ? 1.f : 0.f, skins::motion::hover);
    c.Fill(button, alpha(mix(look.tone, look.Lit(), over), 1 - t), -8);
    c.Fade(1 - t).Text(button.Center().x + .3f, button.Center().y + .2f, Word("Надеть"), look.ink, sButton, .5f);
    c.Fade(t).Text(button.Center().x, button.Center().y, Word("Надет"), Ink(.6f), sButton, .5f);
    if (!worn && c.Click(c.Id("wear"), button)) WearShown();
}
void Skins::State::Column(const Canvas& c, View v) {
    {
        const Box& b = v == View::Small ? preview : tall;
        const Arrive a(c, b, Opening(.03f));
        if (!a.Hidden()) v == View::Person ? Person(a) : Preview(a, b, v);
    }
    if (v != View::Small) return;
    const Arrive a(c, details, Opening(.075f));
    if (!a.Hidden()) Details(a);
}
void Skins::State::Right(const Canvas& c) {
    if (const Arrive a(c, {rightX, 60, rightW, 18}, Opening(0)); !a.Hidden()) a.Text(rightX + 13.5f, 68.3f, Word("Превью"), Ink(.6f), fGroup);
    const bool atOnceThere = columnBefore == View::Person && column != View::Person;      // see Preview
    if (const float t = Eased(columnAge, skins::motion::column); t < 1 && !atOnceThere) Column(c.In("old column").Dead().Fade(1 - t), columnBefore), Column(c.In("column").Fade(t), column);
    else Column(c.In("column"), column);
    if (const Arrive a(c, button, Opening(.11f)); !a.Hidden()) WearButton(a);
}

// ---------------------------------------------------------------- page
Skins::Skins() : state(std::make_unique<State>()) {}
Skins::~Skins() = default;
bool Skins::Start(Gpu& gpu, Context& ctx) {
    AddWords({{"Нож", "Knife"}, {"Перчатки", "Gloves"}, {"Все оружие", "All weapons"}, {"Снаряжение", "Equipment"}, {"Пистолеты", "Pistols"}, {"ПП", "SMGs"}, {"Винтовки", "Rifles"}, {"Снайперки", "Snipers"},
              {"Тяжёлое", "Heavy"}, {"Стандартный", "Default"}, {"Модели", "Models"}, {"Модель", "Model"}, {"Фильтр", "Filter"}, {"Коллекция", "Collection"}, {"Поиск по названию", "Search by name"},
              {"Ничего не найдено", "Nothing found"}, {"Превью", "Preview"}, {"Имя", "Name"}, {"Сид", "Seed"}, {"Цвета", "Colours"}, {"Износ", "Wear"}, {"Без имени", "No name"}, {"Надеть", "Equip"},
              {"Надет", "Equipped"}, {"Надеть скин", "Equip skin"}, {"Наклейки", "Stickers"}, {"Брелок", "Charm"}, {"Пусто", "None"}, {"Вращение", "Rotation"}, {"Базовый набор", "Base set"},
              {"Прямо с завода", "Factory New"}, {"Немного поношенное", "Minimal Wear"}, {"После полевых испытаний", "Field-Tested"}, {"Поношенное", "Well-Worn"}, {"Закалённое в боях", "Battle-Scarred"},
              {"Тайное", "Covert"}, {"Засекреченное", "Classified"}, {"Запрещённое", "Restricted"}, {"Армейское", "Mil-Spec"}, {"Промышленное", "Industrial"}, {"Ширпотреб", "Consumer"}, {"Любая", "Any"},
              {"Оружие", "Weapon"}, {"Редкость", "Rarity"}, {"Порядок", "Order"}, {"От А до Я", "A to Z"}, {"От Я до А", "Z to A"}, {"Сначала редкие", "Rare first"}, {"Сначала обычные", "Common first"},
              {"Нет", "None"}, {"Растёт", "Counts"}, {"Постоянный", "Fixed"}, {"Агент", "Agent"}, {"Chams модели", "Model chams"}, {"Chams рук", "Hand chams"}, {"Набор радио-голосов", "Radio voices"},
              {"Без рукавов", "No sleeves"}, {"Медаль", "Medal"}, {"Музыкальный набор", "Music kit"}, {"Граффити", "Graffiti"}, {"Пирамида", "Pyramid"}, {"Рыба", "Fish"}, {"Мухомор", "Mushroom"},
              {"Рисунок", "Drawing"}, {"Ключ", "Key"}, {"Робот", "Robot"}, {"Кристалл", "Crystal"}, {"Фонарь", "Lantern"}, {"Персонаж", "Character"}, {"Военный", "Soldier"}, {"Манекен", "Dummy"}, {"Агент CS2", "CS2 agent"}});
    state->ctx = &ctx;
    state->own.device = gpu.device, state->own.context = gpu.context;
    if (!SkinCards(gpu)) return false;
    if (!state->gallery.Start(state->own, state->armory) || !state->hands.Start(state->own, state->armory) || !state->figure.Start(state->own)) return gpu.error = state->own.error, false;
    state->armory.Start(state->own, {&state->gallery.Stage(), &state->hands.Stage()});
    return true;
}
void Skins::Draw(const Canvas& stage, float age) {
    State& s = *state;
    const Canvas c = stage.In("skins");
    const float dt = c.ctx->dt;
    s.since += dt, s.titled += dt, s.columnAge += dt, s.largeAge += dt, s.agentTitled += dt;
    if (s.atOnce) s.since = s.titled = 9;
    s.opened = age, s.opening = !s.atOnce && age < 1.2f && age <= s.since + .05f;
    if (s.jump) c.ScrollTo(c.Id("left"), s.offset), s.jump = false;
    if (const View to = s.agent >= 0 ? View::Person : s.rowsOpen ? View::Small : View::Tall; to != s.column) s.columnBefore = s.column, s.column = to, s.columnAge = std::min(0.f, s.since);
    const bool was = s.drawn == View::Large;
    if (c.live) s.Render(c);
    if (was != s.large) s.largeAge = s.atOnce ? 9.f : 0;
    // the enlarged preview and the page fade into each other; the page goes out of focus when it is left
    const float t = Eased(s.largeAge, s.large ? skins::motion::enlarge : skins::motion::shrink), big = s.large ? t : 1 - t;
    if (big < 1) {
        const bool layer = big > 0;
        const Canvas k = c.Dead(s.large);
        if (layer) k.Begin();
        s.Left(k);
        s.Right(k);
        if (layer) k.End({.box = {208, viewTop, 772, viewBottom - viewTop}, .opacity = 1 - big, .blur = s.large ? 7 * t : 0});
    }
    if (big > 0) s.Preview(c.In("large").Dead(!s.large).Fade(big), skins::large, View::Large);
    s.Head(c);
    if (s.armory.Ready(s.scripted)) s.gallery.Step(s.all, c.z, dt, s.atOnce);
}
void Skins::Command(const std::vector<std::string>& words) {
    if (words.size() < 2) return;
    State& s = *state;
    s.scripted = true;
    std::string rest;
    for (size_t i = 2; i < words.size(); i++) rest += (i > 2 ? " " : "") + words[i];
    const auto num = [&](size_t i) { return i < words.size() ? float(std::atof(words[i].c_str())) : 0.f; };
    const std::string& w = words[1];
    if (w == "scroll") s.offset = num(2), s.jump = true;
    else if (w == "open" || w == "go") {
        if (const int found = s.all.Find(rest); rest == "knives" || rest == "gloves" || rest == "agents" || rest == "home" || found >= 0)
            s.Go(rest == "knives" ? Place{Level::Knives} : rest == "gloves" ? Place{Level::Gloves} : rest == "agents" ? Place{Level::Agents} : rest == "home" ? Place{} : Place{Level::Weapon, found});
        if (w == "open") s.since = s.titled = 9;
    }
    else if (w == "loaded") s.atOnce = num(2) > 0;
    else if (w == "load") s.hands.Next(num(2), num(3));
    else if (w == "wait") s.late = num(2);
    else if (w == "cards") for (int i = 0; i < 4; i++) s.nextRows[size_t(i)] = num(size_t(2 + i));
    else if (w == "pictures") s.nextPictures = {num(2), num(3)};
    else if (w == "time") s.hands.Moment(num(2));
    else if (w == "pick") s.Show({s.shown.weapon, s.all.FindSkin(s.shown.weapon, rest)}, true), s.titled = 9;
    else if (w == "side") s.side = int(num(2)) & 1;
    else if (w == "large") s.large = num(2) > 0;
    else if (w == "rows") s.rowsOpen = num(2) > 0;
    else if (w == "alone") s.hands.alone = num(2) > 0;
    else if (w == "turning") s.turning = num(2) > 0;
    else if (w == "yaw") s.yaw = num(2);
    else if (w == "meet") s.personLoads = num(2);
    else if (w == "agent") for (int i = 0; i < int(s.all.agents.size()); i++) if (s.all.agents[size_t(i)].name == rest) s.agent = i;
}
void Skins::Home() {
    state->Go({}), state->since = 9, state->offset = 0, state->jump = true;
    state->Show(state->Worn(state->all.knife[state->side]), false), state->titled = 9;      // the preview begins with the knife that is worn
}
} // namespace fluensia
