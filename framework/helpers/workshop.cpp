#include "../headers/workshop.hpp"
#include "../settings/workshop_content.hpp"
#include "../headers/pane.hpp"
#include "../headers/pictures.hpp"
#include "../headers/posters.hpp"
#include "../headers/workshop_parts.hpp"

namespace fluensia {
namespace {
constexpr Box page{84, 80, 888, 592};
constexpr Box feature{84, 80, 888, 240}, middle{288, 128, 480, 160};
constexpr Box row{84, 336, 888, 32};                // the filters: games, kinds, "Бесплатные" and the counter, which is as wide as its words
constexpr float gamesW = 261, freeW = 166, gap = 12;
constexpr Box list{84, 384, 888, 288};
constexpr float cardW = 288, cardH = 128, stepX = 300, stepY = 140;
constexpr float slideStep = 470.4f;                 // between the middles of two slides
constexpr int slideCount = int(std::size(slides));
constexpr ImU32 ground = hex(0x252427);             // of an addition without a picture

struct Filter { int kind; const char* name; const Shape* icon; };
const Filter filters[]{
    {-1, "Все", &lnc::grid}, {kConfig, "Конфиги", &lnc::carousel}, {kLua, "Lua", &lnc::windowCode}, {kScript, "JS", &lnc::command},
    {kTheme, "Темы меню", &lnc::swatches}, {kAgent, "Агенты", &lnc::person}, {kWeapon, "Оружие и ножи", &lnc::crosshair},
    {kSkybox, "Скайбоксы", &lnc::cloud}, {kMap, "Темы карт", &lnc::map}, {kSound, "Звуки", &lnc::sound},
};
const Shape& IconOf(int kind) {
    for (const auto& f : filters) if (f.kind == kind) return *f.icon;
    return lnc::grid;
}
enum class Shown { Card, Slide, Details };
// The picture of an addition. A portrait stands in the middle of a wide box, 1.5 times as high as the box, before its own blurred copy;
// an addition without a picture is a plate with the icon and the name of its kind
void Picture(const Canvas& c, const Addition& a, Box b, float r, Shown where) {
    const bool wide = where != Shown::Card;
    if (a.theme >= 0) return StillSky(c, b, r, palettes[a.theme], wide ? 4.f : 2.f);
    if (const auto face = a.portrait >= 0 ? Picture(Art::Portrait, a.portrait) : 0; face) {
        if (!wide) return c.Picture(face, b, r);
        c.Picture(Picture(Art::Ground, a.portrait), b, r);
        const float size = 1.5f * b.h;
        const Clip part(c, b);
        return part.Picture(face, Box::Around(b.Center(), size, size));
    }
    if (const auto large = where == Shown::Details && a.wide >= 0 ? Featured(a.wide) : 0; large) {
        const float part = b.w / b.h / 3;           // these pictures are 3:1
        return c.Picture(large, b, r, white, {.5f - part / 2, 0}, {.5f + part / 2, 1});
    }
    c.Fill(b, ground, r);
    if (!wide) return c.Symbol(b.Center().x, b.Center().y, IconOf(a.kind), ink::w(.33f), 24);
    const float y = where == Shown::Slide ? b.y + 46.5f : b.Center().y - 13;        // on a slide it stands above the plate with the name
    Icon(c, b.Center().x, y, IconOf(a.kind), ink::w(.36f), 32);
    Line(c, b.Center().x, y + 36.8f, kinds[a.kind].one, ink::w(.4f), type::semi12, .5f);
}
int Percent(float work) { return int(100 * std::min(std::floor(work / glide::installStep), glide::installSteps) / glide::installSteps); }
std::string Working(float work) { return "Устанавливаю " + std::to_string(Percent(work)) + "%"; }
} // namespace

bool WorkshopPage::Start(Gpu& gpu, Context&) {
    for (const auto& a : Additions()) items.push_back({a.owned});
    return WorkshopShaders(gpu);
}
bool WorkshopPage::Command(const std::vector<std::string>& words) {
    if (words.empty() || words[0] != "workshop") return false;
    const std::string what = words.size() > 1 ? words[1] : "";
    const float value = words.size() > 2 ? float(std::atof(words[2].c_str())) : 0;
    if (what == "next") place++, rest = 0;
    if (what == "scroll") jump = value;
    return true;
}
bool WorkshopPage::Fits(const Addition& a) const {
    return (!game || a.game == game - 1) && (!kind || a.kind == filters[kind].kind) && (!free || !a.price);
}
void WorkshopPage::Show(int item) { shown = item, open = fresh = true; }

void WorkshopPage::Draw(const Canvas& at, float age) {
    const Canvas c = at.In("workshop"), below = c.Dead(open);
    for (auto& i : items)
        if (i.work >= 0 && (i.work += c.ctx->dt) >= glide::installStep * (glide::installSteps + .5f)) i.work = -1, i.owned = true;
    Rising(below, feature, age, 0, glide::workshopAfter[0], [&](const Canvas& q) { Slides(q); });
    Rising(below, {84, 336, 888, 32}, age, 1, glide::workshopAfter[1], [&](const Canvas& q) { Filters(q); });
    Rising(below, list, age, 2, glide::workshopAfter[2], [&](const Canvas& q) { Cards(q); });
    Details(c);
}

// ---------------------------------------------------------------- the carousel
void WorkshopPage::Slides(const Canvas& at) {
    const Canvas c = at.In("slides");
    Pane(c, feature, -20);
    Line(c, 103.9f, 109.3f, "Подборка", ink::t1, type::bold15);
    Line(c, 185.9f, 108.8f, "выбор недели", ink::t2, type::text13);
    const int step = int(Round(c, c.Id("next"), 948, 104, 32, lnc::icon::next, 15, ink::w(.07f)))
                   - int(Round(c, c.Id("back"), 908, 104, 32, lnc::icon::back, 15, ink::w(.07f)));
    if (!c.ctx->scripted && !open) rest += c.ctx->dt;
    if (step || rest > glide::slideRest) place += step ? step : 1, rest = 0;

    const float at0 = glide::slides.To(c, c.Id("place"), float(place));
    float beside[slideCount];
    for (int i = 0; i < slideCount; i++) beside[i] = std::remainder(float(i) - at0, float(slideCount));
    {
        const Clip inside(c, feature);
        for (int i = 0; i < slideCount; i++)
            if (std::abs(beside[i]) < 1.7f) Slide(inside.In(i), slides[i], beside[i]);
    }
    float x = 477;
    for (const float q : beside) {
        const float on = unit(1 - std::abs(q));
        c.Moving().Fill({x, 298, 8 + 10 * on, 4}, mix(ink::w(.25f), ink::t1, on), 2);
        x += 14 + 10 * on;
    }
}
// `beside`: how many slides it stands beside the middle. It turns about its upright axis there and is smaller
void WorkshopPage::Slide(const Canvas& c, int item, float beside) {
    const Addition& a = Additions()[size_t(item)];
    const float t = std::clamp(beside, -1.f, 1.f), off = std::abs(t);
    const bool centred = off < .5f;
    if (c.Click(c.Id("slide"), Box::Around({middle.Center().x + slideStep * beside, middle.Center().y}, centred ? 480.f : 370.f, 160))) {
        if (centred) Show(item);
        else place += t > 0 ? 1 : -1, rest = 0;
    }
    const auto draw = [&](const Canvas& q) {
        Picture(q, a, middle, -16, Shown::Slide);
        if (off > 0) q.Fill(middle, ink::k(.3f * off), -16);
        const Canvas w = q.Fade(1 - off);
        if (off >= 1) return;
        w.Fill({296, 228, 464, 52}, hex(0x18181b, .93f), -8);
        Line(w, 307.9f, 250.3f, a.name, ink::t1, type::semi14);
        Line(w, 307.9f, 268.3f, std::string(a.author) + " · " + gameLong[a.game], ink::t2, type::text12);
        const bool owned = items[size_t(item)].owned;
        float left = 747.5f - Line(w, 747.5f, 258.3f, owned ? "Установлено" : Price(a), a.price || owned ? ink::t1 : ink::t2, type::semi12, 1);
        if (owned) w.Symbol(left - 13, 254.1f, lnc::sealCheck, ink::w(.53f), 14), left -= 20;
        Chip(w, left - 12 - w.Width(kinds[a.kind].one, type::semi11) - 16, 244, kinds[a.kind].one);
    };
    if (beside == 0) return draw(c);
    c.Begin();
    Canvas flat = c.Dead();
    flat.opacity = 1;
    draw(flat);
    const float turn = t * 24 * pi / 180, k = 1 - .14f * off;
    LayerStyle style{.box = middle, .radius = 16, .plane = true};
    for (int i = 0; i < 4; i++) {
        const float u = (i == 1 || i == 2 ? .5f : -.5f) * middle.w * k, v = (i > 1 ? .5f : -.5f) * middle.h * k, s = 1 / (1 + u * std::sin(turn) / 800);
        style.corner[i] = {middle.Center().x + slideStep * beside + u * std::cos(turn) * s, middle.Center().y + v * s};
    }
    c.End(style);
}

// ---------------------------------------------------------------- filters
void WorkshopPage::Filters(const Canvas& at) {
    const Canvas c = at.In("filters");
    static constexpr std::string_view games[]{"Все", gameShort[0], gameShort[1], gameShort[2], gameShort[3]};
    if (Segments(c, c.Id("games"), {row.x, row.y, gamesW, row.h}, games, game, true)) kind = 0;
    const int count = int(std::ranges::count_if(Additions(), [&](const Addition& a) { return Fits(a); }));
    const std::string words = Counted(count, "дополнение", "дополнения", "дополнений");
    const float wide = glide::fade.To(c, c.Id("wide"), c.Width(words, type::semi13) + 24);
    const Box counter{row.Right() - wide, row.y, wide, row.h}, paid{counter.x - gap - freeW, row.y, freeW, row.h};
    Kinds(c, paid.x - gap - (row.x + gamesW + gap));
    const Canvas slid = c.Glide(true, false);
    Pane(c, paid, -10);
    Line(slid, paid.x + 12, 356.8f, "Бесплатные", ink::t2, type::semi13);
    Toggle(slid, c.Id("free"), paid.x + 122, 340, free);
    Pane(c, counter, -10);
    const Clip inside(slid, counter);
    Roll(inside, c.Id("count"), counter.x + 12, 356.8f, words, ink::t2, type::semi13);
}
// The kinds are wider than their box: the chosen one comes to the middle, the wheel moves the row as well
void WorkshopPage::Kinds(const Canvas& at, float width) {
    const Canvas c = at.In("kinds");
    constexpr int count = int(std::size(filters));
    const Box box{row.x + gamesW + gap, row.y, width, row.h};
    Pane(c, box, -10);
    float left[count + 1]{2};
    for (int i = 0; i < count; i++) left[i + 1] = left[i] + c.Width(filters[i].name, type::semi13) + 42;
    const ImGuiID scroll = c.Id("scroll"), way = c.Id("way"), from = c.Id("from"), to = c.Id("to"), last = c.Id("last");
    const float all = left[count], most = all - box.w;
    if (const float before = c.Get(last); before != float(kind)) {
        c.Set(last, float(kind)), c.Set(from, c.Get(scroll)), c.Set(to, std::clamp((left[kind] + left[kind + 1]) / 2 - 157.4f, 0.f, most));
        c.Put(way, 0);
    }
    if (const float moved = glide::Go(c, way, 1, glide::strip), before = c.Get(c.Id("moved"), 1); moved < 1 || before < 1)
        c.ScrollTo(scroll, lerp(c.Get(from), c.Get(to), moved)), c.Set(c.Id("moved"), moved);
    const float offset = c.Scroll(scroll, box, all, 60);
    const Clip inside(c, box);
    const Canvas strip = inside.At(box.x - offset, box.y).Glide(true, false);
    const float x = glide::mark.To(c, c.Id("x"), left[kind]), end = glide::mark.To(c, c.Id("end"), left[kind + 1] - 2);
    strip.Fill({x, 2, end - x, 28}, ink::w(.14f), -8);
    for (int i = 0; i < count; i++) {
        const Box chip{left[i], 0, left[i + 1] - left[i] - 2, 32};
        if (strip.Click(strip.Id("chip", i), chip)) kind = i;
        const float lit = glide::Go(c, c.Id("lit", i), i == kind ? 1.f : strip.Hot(chip) ? .4f : 0.f, glide::tint);
        strip.Symbol(chip.x + 17, 16, *filters[i].icon, ink::w(lerp(.54f, .95f, lit)), 14);
        Line(strip, chip.x + 30, 20.8f, filters[i].name, mix(ink::t2, ink::t1, lit), type::semi13);
    }
}

// ---------------------------------------------------------------- cards
void WorkshopPage::Cards(const Canvas& at) {
    const Canvas c = at.In("cards");
    const auto all = Additions();
    const ImGuiID scroll = c.Id("scroll");
    int count = 0;
    for (size_t i = 0; i < all.size(); i++) {
        Item& item = items[i];
        const bool on = Fits(all[i]);
        const int slot = on ? count++ : item.slot;
        const float x = float(slot % 3) * stepX, y = float(slot / 3) * stepY, seenAt = float(item.slot / 3) * stepY - c.Get(scroll);
        const bool above = seenAt + cardH < 0;
        if (on && item.away > glide::gone) glide::Rest(c, c.Id("x", int(i)), x), glide::Rest(c, c.Id("y", int(i)), y);
        else if (on && slot != item.slot && (above || seenAt > list.h))        // it was out of sight
            glide::Rest(c, c.Id("x", int(i)), x), glide::Rest(c, c.Id("y", int(i)), y + (above ? -glide::hidden : glide::hidden));
        item.away = on ? 0 : item.away + c.ctx->dt, item.slot = slot;
    }
    const float height = float((count + 2) / 3) * stepY - (stepY - cardH);
    if (jump >= 0) c.ScrollTo(scroll, std::min(jump, std::max(0.f, height - list.h))), jump = -1;
    const float offset = c.Scroll(scroll, list, height, 100);
    const Clip inside(c, list);
    const Canvas view = inside.At(list.x, list.y - offset).Moving(c.Scrolling(scroll));
    // what leaves fades where it is, below everything that comes
    for (const bool stays : {false, true})
        for (size_t i = 0; i < all.size(); i++) {
            const Item& item = items[i];
            if ((item.away == 0) != stays) continue;
            const float seen = unit(glide::regroup.To(c, c.Id("seen", int(i)), stays));
            const float x = float(item.slot % 3) * stepX, y = float(item.slot / 3) * stepY;
            const Box b{glide::regroup.To(c, c.Id("x", int(i)), x), glide::regroup.To(c, c.Id("y", int(i)), y), cardW, cardH};
            if (seen <= 0 || b.y - offset > list.h || b.Bottom() < offset) continue;
            Card(view.In(int(i)).Dead(!stays).Fade(seen).At(b.x, b.y).Moving(b.x != x || b.y != y), int(i));
        }
    if (!count) {
        c.Symbol(528, 508, lnc::search, ink::t3, 24);
        Line(c, 528, 542, "Ничего не нашлось", ink::t2, type::semi14, .5f);
    }
}
void WorkshopPage::Card(const Canvas& c, int number) {
    const Addition& a = Additions()[size_t(number)];
    Item& item = items[size_t(number)];
    const Box b{0, 0, cardW, cardH}, face{8, 8, 72, 72}, heart{57, 11, 20, 20};
    const float hint = glide::Go(c, c.Id("near"), item.liked || c.Hot(face), glide::hover);
    if (hint > 0 && c.Click(c.Id("like"), heart)) item.liked = !item.liked;
    if (c.Click(c.Id("card"), b)) Show(number);
    if (c.opacity < 1) c.Fill(b, plateColour, -20);          // a dark plate shines through as long as the glass above it is not all there
    Pane(c, b, -20);
    c.Fill(b, ink::w(.048f * glide::Go(c, c.Id("over"), c.Hot(b), glide::hover)), -20);
    Picture(c, a, face, -12, Shown::Card);
    // the heart shows when the pointer is on the picture, and stays when it is chosen
    const float liked = glide::fade.To(c, c.Id("liked"), item.liked);
    if (hint > 0) {
        const Canvas q = c.Fade(hint);
        q.Disc(heart.Center().x, heart.Center().y, 10, ink::k(.6f));
        Icon(q, heart.Center().x, heart.Center().y, lnc::heart, ink::w(.9f * unit(1 - liked)), 12);
        if (liked > 0) Icon(q, heart.Center().x, heart.Center().y, lnc::heartFilled, alpha(look.tone, unit(liked)), 12 * lerp(.4f, 1, liked));
    }
    Line(c, 91.9f, 26.3f, c.Fit(a.name, 186, type::semi14), ink::t1, type::semi14);
    Line(c, 91.9f, 46.3f, a.author, ink::t2, type::text12);
    const float next = 92 + Chip(c, 92, 57, kinds[a.kind].one) + 4;
    Chip(c, next, 57, gameShort[a.game]);

    c.Fill({8, 88, 272, 32}, ink::w(.055f), -10);
    c.Symbol(27, 104.2f, lnc::download, ink::w(.32f), 14);
    Line(c, 37.9f, 108.3f, a.loads, ink::t2, type::text12);
    if (item.work >= 0) Line(c, 267.4f, 108.3f, Working(item.work), ink::t2, type::semi12, 1);
    else if (item.owned) {
        const float wide = Line(c, 267.4f, 108.3f, "Установлено", ink::t1, type::semi12, 1);
        c.Symbol(267.4f - wide - 13, 104.1f, lnc::sealCheck, ink::w(.53f), 14);
    } else {
        const float x = 267.4f - Line(c, 267.4f, 108.3f, Price(a), a.price ? ink::t1 : ink::t2, type::semi12, 1);
        if (a.old) Line(c, x - 4.7f, 108.3f, "·", ink::t3, type::semi12, .5f), Line(c, x - 9.5f, 108.3f, "Устарело", ink::warn, type::semi12, 1);
    }
}

// ---------------------------------------------------------------- details
void WorkshopPage::Details(const Canvas& at) {
    const Canvas c = at.In("details");
    const float seen = glide::Go(c, c.Id("seen"), open, open ? glide::panelShow : glide::panelHide);
    const float shift = (open ? glide::panelIn : glide::panelOut).To(c, c.Id("shift"), open ? 0 : glide::panelWay);
    if (!open && seen <= 0) return;
    constexpr Box panel{628, 80, 344, 592};
    c.Fill(page, ink::k(.33f * seen), -20);
    Keep(c, 18);
    AsOne(c.Dead(!open), panel, seen, {shift, 0}, 1, [&](const Canvas& q) { Panel(q); });
    if (c.Dead(!open).Click(c.Id("veil"), page)) open = false;
}
void WorkshopPage::Panel(const Canvas& c) {
    const Addition& a = Additions()[size_t(shown)];
    Item& item = items[size_t(shown)];
    constexpr Box panel{628, 80, 344, 592}, view{628, 80, 344, 519.15f}, face{636, 88, 328, 176};
    constexpr ImU32 chip = ink::w(.07f), line = ink::w(.08f);
    Frosted(c, panel, -20, page);
    if (fresh) c.ScrollTo(c.Id("scroll"), 0), fresh = false;
    {
        const float offset = c.Scroll(c.Id("scroll"), view, 542, 60);
        const Clip inside(c, view);
        const Canvas q = inside.At(0, -offset).Moving(c.Scrolling(c.Id("scroll")));
        {                                       // the lower corners are rounder
            const Clip upper(q, {face.x, face.y, face.w, face.h / 2});
            Picture(upper, a, face, -12, Shown::Details);
        }
        {
            const Clip lower(q, {face.x, face.y + face.h / 2, face.w, face.h / 2});
            Picture(lower, a, face, -16, Shown::Details);
        }
        Line(q, 644, 297.8f, a.name, ink::t1, type::bold17);
        Line(q, 643.9f, 320.9f, std::string(a.author) + " · " + gameLong[a.game], ink::t2, type::text13);
        float x = 644 + Chip(q, 644, 333, kinds[a.kind].one, ink::t2, chip) + 4;
        x += Chip(q, x, 333, a.version, ink::t2, chip) + 4;
        if (item.owned) x += Chip(q, x, 333, "Установлено", ink::t1, chip) + 4;
        if (a.old) Chip(q, x, 333, "Устарело", ink::warn, chip);
        float y = 382.9f;
        for (const auto& text : Balanced(q.Wrap(a.about, 312, type::text13))) Line(q, 643.9f, y, text, ink::t2, type::text13), y += 20;
        q.Fill({644, 422.9f, 312, 1}, line);
        Line(q, 643.9f, 455.9f, "Что внутри", ink::t1, type::bold15);
        for (int i = 0; i < 3; i++) {
            q.Symbol(653, 482.1f + 31 * float(i), lnc::sealCheck, ink::w(.55f), 18);
            Line(q, 673.9f, 487.9f + 31 * float(i), kinds[a.kind].inside[i], ink::t1, type::text14);
        }
        q.Fill({644, 570, 312, 36}, ink::w(.045f), -12);
        Line(q, 655.9f, 592.9f, "Нужно меню", ink::t2, type::text13);
        Line(q, 944, 592.9f, a.old ? "до 0.9.4" : "от 1.0.0", a.old ? ink::warn : ink::t1, type::semi13, 1);
    }
    c.Fill({628, 599.15f, 344, 1}, line);
    Install(c, item, a);
    if (Round(c, c.Id("close"), 940, 112.3f, 32, lnc::close, 16, ink::k(.6f))) open = false;
    c.Click(c.Id("panel"), panel);              // what misses the controls does not reach the veil
}
// "Установить", then a bar that fills in steps, then "Установлено" with "Удалить" beside it
void WorkshopPage::Install(const Canvas& at, Item& item, const Addition& a) {
    const Canvas c = at.In(shown);
    constexpr Box bar{644, 616, 312, 40}, done{644, 616, 216, 40}, remove{868, 616, 88, 40};
    const float there = glide::Go(c, c.Id("owned"), item.owned, glide::installed);
    if (there < 1) {
        const Canvas q = c.Fade(1 - there);
        if (item.owned || item.work >= 0) {
            const float work = item.owned ? 1e3f : item.work;
            const Box filled{bar.x, bar.y, std::max(bar.h, bar.w * float(int(std::min(work / glide::installStep, glide::installSteps))) / glide::installSteps), bar.h};
            q.Fill(bar, ink::w(.085f), bar.h / 2);
            q.Fill(filled, ink::w(.165f), bar.h / 2);
            Bubbles(q, c.Id("bubbles"), filled, ink::w(.34f), 70.5f);
            Line(q, bar.Center().x, 641.4f, Working(work), ink::t1, type::semi14, .5f);
        } else if (Capsule(q, c.Id("install"), bar, a.price ? "Купить за " + Price(a) : "Установить", a.price ? &lnc::card : &lnc::download)) {
            if (a.price) ShowToast(*c.ctx, "Оплата скоро появится", &lnc::card);
            else item.work = 0;
        }
    }
    if (there <= 0) return;
    const Canvas q = c.Fade(there);
    q.Fill(done, ink::w(.058f), done.h / 2);
    const float wide = q.Width("Установлено", type::semi14), left = done.Center().x - .5f - (wide + 24) / 2;
    q.Symbol(left + 8, 636, lnc::sealCheck, ink::w(.53f), 16);
    Line(q, left + 24, 641.4f, "Установлено", ink::t1, type::semi14);
    const float lit = glide::Go(c, c.Id("lit"), c.Hot(remove), glide::hover);
    Line(q, remove.Center().x - .5f, 641.4f, "Удалить", mix(ink::t2, ink::t1, lit), type::semi14, .5f);
    if (item.owned && c.Click(c.Id("remove"), remove)) item.owned = false;
}
} // namespace fluensia
