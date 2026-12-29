#include "../headers/updates.hpp"
#include "../settings/workshop_content.hpp"
#include "../headers/pane.hpp"
#include "../headers/settings.hpp"
#include "../headers/workshop_parts.hpp"

namespace fluensia {
namespace {
constexpr Box notes{84, 80, 360, 378}, hero{92, 88, 344, 120}, version{84, 474, 360, 198}, history{460, 80, 512, 592};
constexpr float rowH = 103.2f, pitch = 111.2f, firstRow = 124;
constexpr float textLine = 17.8f, change = 51;  // a line of the description, a change below it
constexpr float ahead = .017f;                  // seconds the springs of a new version are ahead of the click
const Shape* const icons[changeCount]{&lnc::starWand, &lnc::bolt, &lnc::shieldCheck};

std::vector<std::string> About(const Canvas& c, const Release& r) { return Balanced(c.Wrap(r.about, 328, type::text13)); }
} // namespace

bool UpdatesPage::Start(Gpu& gpu, Context&) {
    rows.resize(Releases().size());
    for (size_t i = 0; i < rows.size(); i++) rows[i].slot = int(i);
    return WorkshopShaders(gpu);
}
bool UpdatesPage::Command(const std::vector<std::string>& words) {
    if (words.empty() || words[0] != "updates") return false;
    if (words.size() > 2 && words[1] == "scroll") jump = float(std::atof(words[2].c_str())), jumps = true;
    return true;
}
void UpdatesPage::Draw(const Canvas& at, float age) {
    const Canvas c = at.In("updates");
    Rising(c, notes, age, 0, glide::updatesAfter[0], [&](const Canvas& q) { Notes(q); });
    Rising(c, version, age, 1, glide::updatesAfter[1], [&](const Canvas& q) { Version(q); });
    Rising(c, history, age, 2, glide::updatesAfter[2], [&](const Canvas& q) { History(q); });
}

// ---------------------------------------------------------------- the chosen version
void UpdatesPage::Notes(const Canvas& at) {
    const Canvas c = at.In("notes");
    const Release& now = Releases()[size_t(shown)];
    const Release& last = Releases()[size_t(before)];
    const ImGuiID fade = c.Id("fade"), way = c.Id("way"), scroll = c.Id("scroll");
    // the half of the picture and the end of the description, which moves the list below it, go from where they are
    const float half = float(shown % 2), end = float(About(c, now).size());
    if (fresh) {
        const float p = glide::regroup.To(c, way, 1);
        fromHalf = lerp(fromHalf, float(before % 2), p), fromEnd = lerp(fromEnd, float(About(c, last).size()), p);
        glide::Restart(c, fade, glide::fade, ahead), glide::Restart(c, way, glide::regroup, ahead);
        c.ScrollTo(scroll, 0), fresh = false;
    }
    const float in = unit(glide::fade.To(c, fade, 1)), moved = glide::regroup.To(c, way, 1);
    // both versions lie on each other while they change
    const auto both = [&](auto&& draw) {
        if (in < 1) draw(c.Fade(1 - in), last);
        draw(c.Fade(in), now);
    };
    Pane(c, notes, -20);
    // one picture twice as wide as its box: each version shows the other half of it
    StillSky(c, hero, -12, look.now, 5, {2 * hero.w, 240}, {hero.w * lerp(fromHalf, half, moved), 240 - hero.h});
    c.Fill(hero, ink::k(.13f), -12);
    const float wide = lerp(c.Width(last.when, type::semi11), c.Width(now.when, type::semi11), in) + 16;
    Tag(c, {104, 100, wide, 20}, -6, hero);
    both([](const Canvas& q, const Release& r) { Centred(q, 112, 110, r.when, ink::t1, type::semi11); });
    Roll(c, c.Id("number"), 108, 188.97f, now.version, ink::t1, type::bold36, glide::rollNumber);

    both([&](const Canvas& q, const Release& r) {
        Line(q, 99.75f, 241.87f, r.title, ink::t1, type::bold17);
        float y = 268.85f;
        for (const auto& text : About(q, r)) Line(q, 99.83f, y, text, ink::t2, type::text13), y += textLine;
    });
    const float top = 255.2f + textLine * lerp(fromEnd, end, moved);
    const Box view{84, top, 360, notes.Bottom() - 8 - top};
    const float offset = c.Scroll(scroll, view, 17 + change * float(now.notes.size()), 60);
    if (jumps) c.ScrollTo(scroll, jump), jumps = false;
    const float place = c.ctx->scripted ? c.Get(scroll) : offset;
    if (in < 1) Changes(c.Fade(1 - in).Dead(), last, view, place);
    Changes(c.Fade(in), now, view, place);
}
void UpdatesPage::Changes(const Canvas& c, const Release& r, Box view, float offset) {
    const Clip inside(c, view);
    const Canvas q = inside.At(0, view.y - offset).Glide(false, true);
    float y = 31.04f;
    for (const Note& note : r.notes) {
        Icon(q, 109, y - 6, *icons[note.kind], ink::w(.52f), 18);
        Line(q, 129.87f, y, note.text, ink::t1, type::text14);
        Line(q, 129.9f, y + 20, changeNames[note.kind], ink::t2, type::text12);
        y += change;
    }
}
void UpdatesPage::Version(const Canvas& c) {
    Pane(c, version, -20);
    Line(c, 99.89f, 505.8f, "Твоя версия", ink::t1, type::bold15);
    const float wide = c.Width("1.0.0", type::semi11) + 16;
    Chip(c, 427.6f - wide, 490.5f, "1.0.0", ink::t2, ink::w(.075f));
    const std::string channel = "Канал " + std::string(channels[size_t(preferences.channel)]);
    const struct { const Shape* icon; std::string_view title, about; float y; } lines[]{
        {&lnc::sealCheck, "Самая свежая", "Новее пока не выходило", 537.81f},
        {&lnc::refreshSquare, "Обновления ставятся сами", "При запуске, нажимать ничего не нужно", 584.79f},
        {&lnc::gearFilled, channel, "Меняется в настройках", 631.8f},
    };
    for (const auto& l : lines) {
        Icon(c, 109, l.y - 5.75f, *l.icon, ink::w(.53f), 18);
        Line(c, 129.87f, l.y, l.title, ink::t1, type::text14);
        Line(c, 129.9f, l.y + 20, l.about, ink::t2, type::text12);
    }
}

// ---------------------------------------------------------------- the history
void UpdatesPage::History(const Canvas& at) {
    const Canvas c = at.In("history");
    static constexpr std::string_view parts[]{"Все", changeNames[0], changeNames[1], changeNames[2]};
    Line(c, 463.86f, 102.33f, "История", ink::t1, type::bold17);
    const float wide = SegmentsWidth(c, parts);
    Segments(c, c.Id("kinds"), {972 - wide, 80, wide, 32}, parts, kind, true);

    const auto& all = Releases();
    int count = 0;
    for (size_t i = 0; i < all.size(); i++) {
        Row& row = rows[i];
        const bool on = !kind || all[i].Count(Change(kind - 1)) > 0;
        const int slot = on ? count++ : row.slot;
        if (on && row.away > glide::gone) glide::Rest(c, c.Id("y", int(i)), pitch * float(slot));     // it appears where it belongs
        row = {slot, on ? 0 : row.away + c.ctx->dt};
    }
    // what leaves fades where it is, below everything that comes
    for (const bool stays : {false, true})
        for (size_t i = 0; i < all.size(); i++) {
            if ((rows[i].away == 0) != stays) continue;
            const float seen = unit(glide::regroup.To(c, c.Id("seen", int(i)), stays)), goal = pitch * float(rows[i].slot);
            const float y = glide::restack.To(c, c.Id("y", int(i)), goal);
            if (seen > 0) Entry(c.In(int(i)).Dead(!stays).Fade(seen).At(history.x, firstRow + y).Moving(y != goal), int(i), stays && std::abs(y - goal) > .5f);
        }
}
void UpdatesPage::Entry(const Canvas& at, int number, bool travels) {
    const Release& r = Releases()[size_t(number)];
    constexpr Box b{0, 0, history.w, rowH}, face{8, 8, 87.2f, 87.2f};
    const ImGuiID id = at.Id("row");
    const bool over = at.Hot(b), down = over && at.ctx->pressed == id && ImGui::IsMouseDown(0);
    if (at.Click(id, b) && shown != number) before = shown, shown = number, fresh = true;
    const float on = glide::Go(at, at.Id("on"), shown == number, glide::tint);
    const float lit = glide::Go(at, at.Id("lit"), down ? .7f : over ? 1.f : 0.f, glide::hover);
    const Canvas c = Held(at, id, b);
    if (travels && on < 1) PaneOver(c, b, -20);              // other rows lie behind it
    else {
        if (c.opacity < 1) c.Fill(b, alpha(plateColour, 1 - on), -20);      // a dark plate shines through as long as the glass above it is not all there
        if (on < 1) Pane(c, b, -20);
    }
    c.Fill(b, alpha(mix(look.tone, Brighter(look.tone), lit), on), -20);
    // three parts of one picture lie side by side
    StillSky(c, face, -12, look.now, 4, {3 * face.w, 174.4f}, {face.w * float(number % 3), 174.4f - face.h});
    c.Fill(face, ink::k(.13f), -12);
    c.Fill(b, ink::w(.145f * lit * (1 - on)), -20);
    const auto tone = [&](ImU32 light, float dark) { return mix(light, alpha(look.ink, dark), on); };
    Line(c, 51.6f, 57.5f, r.version, ink::t1, type::bold17, .5f);
    Line(c, 106.9f, 46.36f, r.title, tone(ink::t1, 1), type::semi15);
    Line(c, 106.9f, 68.36f, std::string(r.when) + " · " + Counted(int(r.notes.size()), "изменение", "изменения", "изменений"), tone(ink::t2, .6f), type::text12);
    constexpr float places[]{399.44f, 438, 476.46f};
    for (int k = 0; k < changeCount; k++) {
        const int n = r.Count(Change(k));
        Icon(c, places[k], 51, *icons[k], tone(ink::w(n ? .56f : .3f), n ? .62f : .32f), 14);
        Line(c, places[k] + 11.2f, 56.4f, std::to_string(n), tone(n ? ink::t1 : ink::t3, n ? 1.f : .4f), type::semi13);
    }
}
} // namespace fluensia
