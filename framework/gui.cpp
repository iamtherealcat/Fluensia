#include "headers/menu.hpp"
#include "settings/layout.hpp"
#include "settings/motion.hpp"
#include "settings/words.hpp"
#include "settings/workshop_content.hpp"
#include "headers/arrival.hpp"
#include "headers/pane.hpp"
#include "headers/pictures.hpp"
#include "headers/rows.hpp"
#include "headers/icons.hpp"
#include "headers/host.hpp"
#include "data/ids.h"

namespace fluensia {
using namespace layout;
namespace {
constexpr float hudGap = 37;                        // between the preview of the page Экран and its cards

// the material of a card once more, over the sidebar
void Inlay(const Canvas& c, Box b, float r, float over = 0) {
    if (look.solid) c.Fill(b, hex(0x1D1D1D), r);
    else if (look.black) c.Fill(b, hex(0x272727), r);
    else c.Fill(b, hex(0x363636, .56f), r), c.Fill(b, hex(0x1A1A1A, .0065f * look.dim), r);
    c.Fill(b, Ink(.04f * over), r);
}
} // namespace

Menu::Menu() {
    auto& service = pages[pMenu].tabs[0].groups.back().rows;
    service[service.size() - 2].open = [this](const Canvas& c, ImGuiID id, Box b) { OpenAbout(c, id, b); };
    service.back().open = [this](const Canvas& c, ImGuiID id, Box b) { OpenChat(c, id, b); };
}
bool Menu::Start(Gpu& gpu, Context& ctx) {
    MenuWords();
    chat = {{"Mira", "21:04", "Кто на мираж? Нужен пятый"}, {"kolya", "21:06", "Обнова норм, иконки огонь"}, {"Mira", "21:07", std::string(userName) + ", скинь конфиг на AWP"}};
    std::vector<Row*> all;                  // what a configuration holds: everything but the look of the menu
    Rows([&](Row& r) { all.push_back(&r); });
    configs.Bind(std::move(all));
    return gpu.AddShader("picker", ResourceText(SHADER_PICKER)) && gpu.AddShader("squares", ResourceText(SHADER_SQUARES))
        && players.Start(gpu, ctx) && world.Start(gpu, ctx) && configs.Start(gpu, ctx) && skins.Start(gpu, ctx);
}
void Menu::Open(int index, int tab) {
    index = std::clamp(index, 0, int(pageCount) - 1);
    if (index == pSkins) skins.Home();
    if (tab >= 0 && tab < int(pages[size_t(index)].tabs.size())) pages[size_t(index)].tab = tab;
    page = index, search.clear();
}
void Menu::Show() { first = look, shown = 0, before = -1, whole = opened, age = -motion::groupsLate; }
void Menu::Place(ImVec2 stage) {
    const float k = Pixels(), w = menuW * k, h = menuH * k;
    if (stage.x != placed.x || stage.y != placed.y) placed = stage, window.x = (stage.x - w) / 2, window.y = (stage.y - h) / 2;
    else if (w != window.w) window.x += (window.w - w) / 2, window.y += (window.h - h) / 2;       // another scale: the middle stays
    window.w = w, window.h = h;
    window.x = std::clamp(window.x, std::min(0.f, stage.x - w), std::max(0.f, stage.x - w)), window.y = std::clamp(window.y, 0.f, std::max(0.f, stage.y - h));
}

template <class Each> void Menu::Rows(Each each) {
    for (auto& p : pages) if (&p != &pages[pMenu]) for (auto& t : p.tabs) for (auto& g : t.groups) for (auto& r : g.rows) each(r);
    for (auto& g : players.groups) for (auto& r : g.rows) each(r);
}
void Menu::Keep() { Rows([](Row& r) { r.Keep(); }); }
void Menu::Revert() { Rows([](Row& r) { r.Back(); }); }
std::vector<Shelf> Menu::Shelves() {
    std::vector<Shelf> s;
    for (int i = 0; i < pageCount; i++) {
        auto& p = pages[size_t(i)];
        for (int t = 0; t < int(p.tabs.size()); t++) s.push_back({i, t, p.tabs.size() > 1 && t ? std::string(Word(p.title)) + " \xe2\x80\xba " + std::string(Word(p.tabs[size_t(t)].title)) : p.title, &p.tabs[size_t(t)].groups});
        if (i == pPlayers) s.push_back({i, 0, p.title, &players.groups});
        if (i == pWorld) s.push_back({i, 0, p.title, &world.Groups()});
        if (i == pConfigs) s.push_back({i, 0, p.title, &configs.groups});
    }
    return s;
}
Row* Menu::Find(std::string_view path) {
    std::vector<std::string_view> part;
    for (size_t at = 0; at <= path.size();) {
        const size_t end = std::min(path.find('/', at), path.size());
        part.push_back(path.substr(at, end - at)), at = end + 1;
    }
    size_t n = 0;
    const auto next = [&] { return n < part.size() ? part[n++] : std::string_view(); };
    const auto name = next();
    for (auto& p : pages) {
        if (p.title != name) continue;
        const auto tab = p.tabs.size() > 1 ? next() : std::string_view();
        const auto group = next(), row = next(), inner = next();
        for (auto& t : p.tabs) for (auto& g : t.groups) for (auto& r : g.rows) {
            if (t.title != tab || g.title != group || r.label != row) continue;
            if (inner.empty()) return &r;
            for (auto& s : r.sub) if (s.label == inner) return &s;
        }
    }
    return nullptr;
}

bool Menu::Command(const std::vector<std::string>& w) {
    if (w.empty()) return false;
    const auto num = [&](size_t i) { return i < w.size() ? float(std::atof(w[i].c_str())) : 0.f; };
    if (w[0] == "players") players.Command(w);
    else if (w[0] == "world") world.Command(w);
    else if (w[0] == "configs") configs.Command(w);
    else if (w[0] == "skins") skins.Command(w);
    else if (w[0] == "page") Open(int(num(1)), int(num(2))), shownPage = page, before = -1, whole = age = shown = opened;
    else if (w[0] == "tab") pages[size_t(page)].tab = tabBefore = int(num(1));
    else if (w[0] == "scroll") scrollTo = num(1);
    else if (w[0] == "fixed") fixed = true;
    else if (w[0] == "theme") look.theme = int(num(1)), look.Jump();
    else if (w[0] == "accent") look.accent = hex(unsigned(std::strtoul(w.size() > 1 ? w[1].c_str() : "", nullptr, 16))), look.Jump();
    else if (w[0] == "black") look.black = num(1) > .5f, look.Jump();
    else if (w[0] == "hud") hud.clock = num(1);
    else if (w[0] == "design") design = Design(int(num(1)));
    else return false;
    return true;
}

void Menu::Sidebar(const Canvas& c) {
    c.Symbol(31.3f, 35.95f, icon::logo, look.tone, icon::logo.w * .2975f);
    c.Text(49.5f, 27.8f, "Fluensia", Ink(1), fBrand);
    c.Text(49.8f, 46.6f, "v 0.7.3", Ink(.37f), fMark);

    const Box s = Box::Around({sideW / 2, searchY}, navW, searchH);
    const ImGuiID field = c.Id("search");
    Inlay(c, s, -navRound, c.Go(c.Id("search over"), c.Hot(s) ? 1.f : 0.f, motion::hover));
    c.Symbol(navIcon, searchY, icon::search, Ink(.6f), 20);
    if (c.live && ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_K)) ImGui::SetKeyboardFocusHere();
    c.Field(field, {49.5f, s.y, 116, s.h}, search, Word("Поиск функций"), Ink(1), Ink(.37f), fRow);
    if (!search.empty()) {
        if (IconButton(c, c.Id("clear"), s.Right() - 14, searchY, icon::close, .5f, 14, 20)) search.clear();
    } else c.Symbol(173.4f, searchY + .3f, icon::command, Ink(.42f), 20), c.Text(185.8f, searchY + .3f, "K", Ink(.42f), fSmall, 1);

    for (float y : navLine) c.Fill({12, y - .4f, sideW - 24, .8f}, Ink(.06f));
    for (int i = 0; i < pageCount; i++) {
        const Page& p = pages[size_t(i)];
        const Box b = Box::Around({sideW / 2, navY[i]}, navW, navH);
        if (c.Click(c.Id("nav", i), b)) Open(i);
        const bool here = shownPage == i;
        const float on = c.Go(c.Id("on", i), here ? 1.f : 0.f, here ? motion::enter : motion::leave), over = c.Go(c.Id("over", i), c.Hot(b) ? 1.f : 0.f, motion::hover);
        const Give k(c, c.Id("nav", i), b, .985f);
        k.Fill(b, Ink(.085f * on + .056f * over * (1 - on)), -navRound);
        const float ink = lerp(.6f, 1, std::max(on, over));
        k.Fade(1 - on).Symbol(navIcon, navY[i], *p.icon, Ink(ink), 20);
        k.Fade(on).Symbol(navIcon, navY[i], *p.chosen, look.tone, 20);
        k.Text(navText, navY[i], Word(p.title), Ink(ink), fNav);
    }
    if (c.Click(c.Id("profile"), profile)) OpenProfile(c, c.Id("profile box"), profile);
    const Give k(c, c.Id("profile"), profile, .985f);
    Inlay(k, profile, -navRound, c.Go(c.Id("profile over"), c.Hot(profile) || c.IsOpen(c.Id("profile box")) ? 1.f : 0.f, motion::hover));
    const Box face{20, 588, 32, 32};
    if (const auto picture = Picture(Art::Avatar, 0)) k.Picture(picture, face, -navRound);
    else k.Fill(face, Ink(.12f), -navRound);
    k.Text(59.6f, 596.6f, userName, Ink(1), fButton);
    k.Text(60, 613.2f, Word("до 12.03"), Ink(.39f), fSmall, 0, 10.4f);
}

void Menu::Top(const Canvas& stage, int index) {
    if (index == pSkins) return;                // has its own
    const Canvas c = stage.In(index);
    c.Text(titleX, titleY, Word(index == found ? "Поиск" : pages[size_t(index)].title), Ink(1), fTitle);
    if (index != found && pages[size_t(index)].tabs.size() > 1) Tabs(c, pages[size_t(index)]);
}
void Menu::Tabs(const Canvas& c, Page& p) {
    float x = titleX;
    for (int i = 0; i < int(p.tabs.size()); i++) {
        const Tab& t = p.tabs[size_t(i)];
        const float lead = t.icon ? t.icon->w + tabLead : 0, w = c.Width(Word(t.title), fRow) + lead + 2 * tabPad;
        const Box b{x, tabY - tabH / 2, w, tabH};
        if (c.Click(c.Id("tab", i), b) && p.tab != i) tabBefore = p.tab, p.tab = i, turned = 0;
        const float on = c.Go(c.Id("tab on", i), p.tab == i ? 1.f : 0.f, motion::tab), over = c.Go(c.Id("tab over", i), c.Hot(b) ? 1.f : 0.f, motion::hover);
        const Give k(c, c.Id("tab", i), b);
        k.Fill(b, mix(Ink(.052f + .04f * over), look.tone, on), -8);
        const ImU32 ink = mix(Ink(lerp(.6f, 1, over)), onAccent, on);
        if (t.icon) k.Symbol(x + tabPad + t.icon->w / 2, tabY, *t.icon, ink, t.icon->w);
        k.Text(x + tabPad + lead, tabY, Word(t.title), ink, fRow);
        x += w + tabGap;
    }
}

void Menu::Groups(const Canvas& stage, Page& p, int tab, float since) {
    const int index = int(&p - pages.data());
    const float top = p.tabs.size() > 1 ? firstTabbed : index == pScreen ? clipTop + Hud::height + hudGap : firstCard;
    const Box view{sideW, clipTop, menuW - sideW, menuH - clipTop};
    const Clip in(stage.In(tab), view);
    const ImGuiID id = in.Id("scroll");
    if (scrollTo >= 0 && in.live) in.ScrollTo(id, scrollTo), scrollTo = -1;
    auto& groups = p.tabs[size_t(tab)].groups;
    // rows that mean nothing while a switch of the same page is off
    for (auto& g : groups) for (auto& r : g.rows) if (!r.needs.empty())
        for (auto& other : groups) for (auto& s : other.rows) if (s.label == r.needs) r.dead = !s.on;
    // places first: the groups come in by their upper edge, left before right
    struct Place { Group* group; float x, y; };
    std::vector<Place> places;
    float y[2]{top, top};
    for (auto& g : groups) places.push_back({&g, g.column ? columnR : columnL, y[g.column]}), y[g.column] += CardHeight(g) + cardGap;
    std::stable_sort(places.begin(), places.end(), [](const Place& a, const Place& b) { return a.y != b.y ? a.y < b.y : a.x < b.x; });
    const float at = in.Scroll(id, view, std::max(y[0], y[1]) - cardGap + 16 - view.y);
    const Canvas k = in.At(0, -at).Moving(in.Scrolling(id));
    int order = 0;
    if (index == pScreen) {
        const Box card{columnL, clipTop, menuW - columnL - 16, Hud::height};
        const Part s(k, order++, since, card);
        std::vector<const Row*> keys;
        Rows([&](const Row& r) { if (r.bind.listed) keys.push_back(&r); });
        hud.Draw(s, card, pages, keys);
    }
    for (const auto& place : places) {
        const float h = CardHeight(*place.group);
        const Part s(k, order++, since, CardArea(place.x, place.y, columnW, h));
        DrawGroup(s, place.x, place.y, *place.group);
        if (index == pMenu && place.group->head > 0) Tiles(s, place.x, place.y);
    }
}
void Menu::Sheet(const Canvas& stage, int index, float since) {
    const Canvas c = stage.In(index);
    if (index == found) return Results(c, since);
    if (index == pPlayers) return players.Draw(c, since);
    if (index == pWorld) return world.Draw(c, since);
    if (index == pSkins) return skins.Draw(c, since);
    if (index == pConfigs) return configs.Draw(c, since);
    Page& p = pages[size_t(index)];
    if (p.tabs.size() > 1) {
        const float t = look.motion ? ease::cssOut(unit(turned / motion::sheet.seconds)) : 1;
        if (t < 1 && index == shownPage) {          // the groups of both tabs cross-fade
            const Box area{sideW, clipTop, menuW - sideW, menuH - clipTop};
            c.Begin(), Groups(c.Dead(), p, tabBefore, opened), c.End({.box = area, .opacity = 1 - t});
            c.Begin(), Groups(c, p, p.tab, opened), c.End({.box = area, .opacity = t});
            return;
        }
    }
    Groups(c, p, p.tab, since);
}

void Menu::Results(const Canvas& stage, float since) {
    if (asked != search) hits = Search(Shelves(), asked = search);
    const Box view{sideW, clipTop, menuW - sideW, menuH - clipTop};
    const Clip in(stage, view);
    if (hits.empty()) {
        const float t = unit(since / .15f);
        in.Fade(t).Symbol((sideW + menuW) / 2, 280, icon::search, Ink(.35f), 32, .8f);
        in.Fade(t).Text((sideW + menuW) / 2, 312, Word("Ничего не найдено"), Ink(.6f), fRow, .5f);
        return;
    }
    const ImGuiID id = in.Id("scroll");
    const float at = in.Scroll(id, view, in.Get(sub(id, 7)) - view.y);
    const Canvas k = in.At(0, -at).Moving(in.Scrolling(id));
    float y[2]{firstCard, firstCard};
    int order = 0;
    for (auto& hit : hits) {
        const int column = y[1] < y[0];
        const float x = column ? columnR : columnL, h = rowH * float(hit.rows.size()) + 2 * cardPad;
        const Part s(k, order, since, CardArea(x, y[column], columnW, h));
        const Canvas g = s.In(order++);
        // the title leads to the place of the rows
        const Box link{x + 8, y[column] - 28, g.Width(hit.title, fGroup) + 32, 22};
        const float over = g.Go(g.Id("over"), g.Hot(link) ? 1.f : 0.f, motion::hover);
        g.Text(x + 14, y[column] - titleUp, hit.title, Ink(lerp(.67f, 1, over)), fGroup);
        g.Fade(over).Symbol(x + 24 + g.Width(hit.title, fGroup), y[column] - titleUp, icon::arrowRight, Ink(1), 16);
        if (g.Click(g.Id("go"), link)) return Open(hit.page, hit.tab);
        CardBox(g, {x, y[column], columnW, h});
        for (int i = 0; i < int(hit.rows.size()); i++) {
            const float top = y[column] + cardPad + rowH * float(i);
            if (i) Divider(g, x + 14, top, columnW - 28);
            DrawRow(g, g.Id("row", i), x, top + rowH / 2, columnW, *hit.rows[size_t(i)]);
        }
        y[column] += h + cardGap;
    }
    in.Set(sub(id, 7), std::max(y[0], y[1]) - cardGap + 16);
}

void Menu::Draw(const Canvas& stage) {
    const float dt = stage.ctx->dt;
    whole += dt, age += dt, shown += dt, going += dt, turned += dt, remade += dt;
    configs.Step(dt), StepDesign(stage);
    if (building >= 0) {
        building += dt;
        if (building >= (wantBlack ? motion::away : motion::kept)) {
            look.black = wantBlack, look.Jump(), building = -1, stage.ctx->CloseAll(), Revert(), Open(pLegit);
            shownPage = page, before = -1, whole = opened, age = dt, remade = 0;
            Outside(stage);             // it was drawn before with the old ground
        } else if (wantBlack) return;
    }
    // another page: the old one goes at once, the groups of the new one start a little later
    const int want = search.empty() ? page : found;
    if (want != shownPage) {
        above = want < shownPage, before = shownPage, shownPage = want, going = whole = 0, age = -motion::late, turned = opened;
        // every page opens at its top
        if (want == pPlayers) players.Command({"players", "scroll", "0"});
        else if (want == pWorld) world.Command({"world", "scroll", "0"});
        else if (want == pConfigs) configs.Command({"configs", "scroll", "0"});
        else if (want != pSkins && want != found && scrollTo < 0) scrollTo = 0;
    }

    const Canvas c = stage.At(window.x, window.y).Scaled(Pixels()).In("menu").Moving(moving);
    room = c.Pixels({0, 0, menuW, menuH});
    const auto risen = [&](const motion::Pace& p) { return look.motion ? p.curve(unit(shown / p.seconds)) : 1; };
    const Box all{0, 0, menuW, menuH};
    const float in = risen(motion::window), seen = look.black && look.motion ? lerp(.77f, 1, unit(remade / motion::bright)) : 1;
    const bool coming = in < 1 || seen < 1;
    if (coming) c.Begin();
    Sky(c, all, -menuRound);
    SidePane(c.Fade(in), {0, 0, sideW, menuH}, menuRound);
    const bool moves = std::exchange(look.motion, look.motion && remade > 0);       // a new window shows its states at once
    Sidebar(c);
    look.motion = moves;
    if (States() == applied) Apply();           // small windows are drawn after the page: what was chosen there is still only in the rows
    Follow();
    if (before >= 0) {
        const float t = look.motion ? motion::gone.curve(unit(going / motion::gone.seconds)) : 1;
        c.Begin(), Sheet(c.Dead(), before, opened), Top(c.Dead(), before), c.End({.box = {sideW, 0, menuW - sideW, menuH}, .opacity = 1 - t, .blur = .4f * t});
        if (t >= 1) before = -1;
    }
    {
        const Turn t(c, whole, above, {sideW, 0, menuW - sideW, menuH});
        Sheet(t, shownPage, age), Top(t, shownPage);
    }
    Apply();
    applied = States();
    if (coming) c.End({.box = all, .opacity = in * seen, .scale = lerp(.96f, 1, in), .pivot = all.Center(), .shift = {0, 20 * (1 - risen(motion::settle))}});
    if (building >= 0 && !wantBlack) ::fluensia::Keep(c, 2);
    if (const float left = 1 - motion::old.curve(unit((remade + dt) / motion::old.seconds)); !look.black && left > .01f && look.motion)
        c.Begin(), c.Glass(all, 0, -menuRound), c.End({.box = all, .opacity = left, .blur = motion::haze * (1 - left)});
    if (players.lead >= 0) Open(std::exchange(players.lead, -1));

    const auto& io = ImGui::GetIO();
    if (stage.Press(window)) moving = true, held = window, from = io.MousePos;
    if (!io.MouseDown[0]) moving = false;
    if (moving && !fixed) window.x = held.x + (io.MousePos.x - from.x) / stage.z, window.y = held.y + (io.MousePos.y - from.y) / stage.z;
}
} // namespace fluensia
