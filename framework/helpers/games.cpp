#include "../headers/games.hpp"
#include "../data/launcher_ids.h"
#include "../headers/pane.hpp"
#include "../headers/posters.hpp"

namespace fluensia {
const GameInfo games[gameCount]{
    {"Counter-Strike 2", "CS2", "Шутер", "1.0.0", "Сегодня", "Можно запускать", "Работает", true, true,
     "Меню открывается прямо в матче.", {"Визуалы и ESP", "Смена скинов в матче", "Конфиги"},
     "Готово к запуску", "Fluensia сама найдёт игру и\nподключится", "Запустить"},
    {"Valorant", "VAL", "Шутер", "0.9.2", "Вчера", "Запуск после обновления", "Обновляется", false, false,
     "Меню вернётся после обновления.", {"Визуалы и ESP", "Подсказки умений", "Конфиги"},
     "Ждём обновление", "Игра обновилась, Fluensia\nподстраивается под неё", "Сообщить"},
    {"Dota 2", "Dota", "MOBA", "0.8.0", "3 дня назад", "Можно запускать", "Работает", false, true,
     "Меню открывается поверх матча.", {"Таймеры лагерей", "Счётчик золота", "Конфиги"},
     "Готово к запуску", "Fluensia сама найдёт игру и\nподключится", "Запустить"},
    {"Call of Duty", "CoD", "Шутер", "—", "В разработке", "Запуск пока закрыт", "В разработке", false, false,
     "Поддержка ещё в разработке.", {"Визуалы и ESP", "Конфиги", "Настройки меню"},
     "Скоро откроется", "Запуск появится вместе\nс первой версией", "Сообщить"},
};
namespace {
constexpr float left = 84, top = 80, pitch = 226, cardW = 210, cardH = 380;
constexpr Box details{84, 476, 888, 196}, launch{770, 612, 182, 40};
constexpr Way change{.18f, ease::cssOut};       // everything that changes with the chosen game or the phase
constexpr ImU32 raised = hex(0x252427);         // plates that lie on a plate
constexpr ImU32 veil = hex(0x17151d);           // over the lower half of a poster

// how far a start is, in percent, at these frames of the recording (60 a second) after the click; the bar follows a little later
struct Mark { float frame, value; };
constexpr Mark marks[]{{0, 0}, {8.5f, 1}, {14.8f, 5}, {25, 10}, {43, 15}, {48.8f, 18}, {49.5f, 20}, {57.3f, 23}, {67, 27}, {79.5f, 27}, {80.3f, 29}, {83, 30}, {94.5f, 35}, {97, 38}, {97.5f, 40},
                       {109.5f, 45}, {112, 48}, {112.5f, 50}, {121, 55}, {127, 58}, {127.5f, 60}, {141, 60}, {155.5f, 65}, {157, 68}, {157.5f, 70}, {164.5f, 73}, {171, 76}, {177, 76}, {184.8f, 79}, {186, 80},
                       {193, 82}, {198, 82}, {199.5f, 84}, {205, 84}, {213, 87}, {225, 87}, {227.5f, 88}, {236.5f, 88}, {238, 90}, {244.8f, 93}, {254.5f, 97}, {257.8f, 99}, {258.5f, 100}};
constexpr float follow = 10;                    // of the bar, per second
constexpr float findsUntil = 1.345f, startsUntil = 2.595f, joinsUntil = 4.528f, leavesAt = 5.425f;      // seconds of the phases
constexpr Way arrive{.233f, ease::inOut};       // the card of the start comes and goes
float Value(float seconds) {
    const float at = seconds * 60;
    for (size_t i = 1; i < std::size(marks); i++)
        if (at < marks[i].frame) return at <= marks[i - 1].frame ? marks[i - 1].value : lerp(marks[i - 1].value, marks[i].value, (at - marks[i - 1].frame) / (marks[i].frame - marks[i - 1].frame));
    return 100;
}
int Shown(float seconds) { return int(Value(seconds + 2 / 60.f) + .01f); }         // the digits need some time to be read
const char* Phase(float t) { return t < findsUntil ? "Ищем игру…" : t < startsUntil ? "Запускаем игру…" : t < joinsUntil ? "Подключаем Fluensia…" : "Fluensia запущена"; }

// a convex outline with round corners
void Outline(const Canvas& c, std::span<const ImVec2> p, float r, ImU32 color) {
    const size_t n = p.size();
    const auto unitWay = [](ImVec2 a, ImVec2 b) { const float x = b.x - a.x, y = b.y - a.y, l = std::sqrt(x * x + y * y); return ImVec2{x / l, y / l}; };
    for (size_t i = 0; i < n; i++) {
        const ImVec2 u = unitWay(p[i], p[(i + n - 1) % n]), v = unitWay(p[i], p[(i + 1) % n]);
        const float half = std::acos(std::clamp(u.x * v.x + u.y * v.y, -1.f, 1.f)) / 2, along = r / std::tan(half), away = r / std::sin(half);
        const ImVec2 middle = unitWay({}, {u.x + v.x, u.y + v.y}), o{p[i].x + middle.x * away, p[i].y + middle.y * away};
        const float a = std::atan2(p[i].y + u.y * along - o.y, p[i].x + u.x * along - o.x);
        float b = std::atan2(p[i].y + v.y * along - o.y, p[i].x + v.x * along - o.x);
        while (b - a > pi) b -= 2 * pi;
        while (b - a < -pi) b += 2 * pi;
        c.dl->PathArcTo(c.P(o), r * c.z, a, b, 12);
    }
    c.dl->PathFillConvex(c.C(color));
}
// A tab that hangs from an edge (or stands on one): round at its free end, with a hollow curve where it leaves the edge
void Tab(const Canvas& c, Box b, float r, float foot, bool stands, ImU32 color) {
    ImVec2 p[64];
    int n = 0;
    const auto arc = [&](float x, float y, float radius, float from, float to) {
        for (int i = 0; i <= 10; i++) { const float a = lerp(from, to, float(i) / 10) * pi / 180; p[n++] = {x + radius * std::cos(a), y + radius * std::sin(a)}; }
    };
    arc(b.w + foot, foot, foot, 270, 180), arc(b.w - r, b.h - r, r, 0, 90), arc(r, b.h - r, r, 90, 180), arc(-foot, foot, foot, 0, -90);
    auto& dl = *c.dl;
    if (stands) for (int i = n; i-- > 0;) dl.PathLineTo(c.P(b.x + p[i].x, b.Bottom() - p[i].y));
    else for (int i = 0; i < n; i++) dl.PathLineTo(c.P(b.x + p[i].x, b.y + p[i].y));
    dl.PathFillConcave(c.C(color));
}
// A block of the page that comes in: it rises a little while it appears
template <class Content> void Rise(const Canvas& c, Box b, float age, float after, Content draw) {
    const float t = look.motion ? age - after : 9, response = .4f, ratio = .9f, w = 2 * pi / response, wd = w * std::sqrt(1 - ratio * ratio);
    if (t <= 0) return;
    const float p = t > 1 ? 1 : 1 - std::exp(-ratio * w * t) * (std::cos(wd * t) + ratio * w / wd * std::sin(wd * t));
    if (p >= .999f) return draw(c);
    c.Begin();
    draw(c.At(0, 12 * (1 - p)).Moving());
    c.End({.box = b.Grow(12, 24), .opacity = unit(p)});
}
void Lines(const Canvas& c, float x, float y, std::string_view text, float step, ImU32 color, int role) {
    for (size_t at = 0; at <= text.size(); y += step) {
        const size_t end = std::min(text.find('\n', at), text.size());
        Line(c, x, y, text.substr(at, end - at), color, role);
        at = end + 1;
    }
}
} // namespace

bool GamesPage::Start(Gpu& gpu) {
    for (int i = 0; i < gameCount; i++) mode[i] = !games[i].inside;
    return gpu.AddShader("launcher.game", ResourceText(SHADER_GAME));
}
void GamesPage::Command(const std::vector<std::string>& words) {
    if (words.size() > 1 && words[0] == "game") Choose(std::atoi(words[1].c_str()));
    if (words.size() > 1 && words[0] == "since") {      // this long after the start
        Run(chosen);
        for (const float goal = float(std::atof(words[1].c_str())); since < goal;) Advance(1 / 60.f);
    }
}
void GamesPage::Run(int game) { running = game, since = bar = 0, started = false, HideToast(); }
void GamesPage::Advance(float dt) {
    bar = lerp(bar, Value(since) / 100, 1 - std::exp(-follow * dt));
    since += dt;
}
void GamesPage::Quit() { running = -1, since = 0, started = false; }

void GamesPage::Draw(const Canvas& stage, float age) {
    const Canvas c = stage.In("games");
    constexpr float after[gameCount + 1]{.035f, .045f, .075f, .12f, .16f};     // seconds until a card and the lower pane come in
    for (int i = 0; i < gameCount; i++) Rise(c, {left + pitch * float(i), top, cardW, cardH}, age, after[i], [&](const Canvas& q) { Card(q.In(i), i); });
    Rise(c, details, age, after[gameCount], [&](const Canvas& q) { Details(q); });
}

// ---------------------------------------------------------------- a card
void GamesPage::Card(const Canvas& c, int i) {
    const GameInfo& g = games[i];
    const Box b{left + pitch * float(i), top, cardW, cardH};
    const float x = b.x, middle = x + 104.8f;
    const bool on = i == chosen;
    if (c.Click(c.Id("card"), b)) chosen = i;
    const float sel = c.Go(c.Id("on"), on, change), lit = std::max(sel, .7f * c.Go(c.Id("lit"), c.Hot(b), change));
    const Box inner{x + 8, 324, 194, 128}, modes{x + 39.5f, 424.5f, 132, 27.5f};
    if (const auto picture = Poster(i); picture && c.ctx->gpu) {
        Quad q = c.Make(b, 20, c.ctx->gpu->Shader("launcher.game"));
        q.texture[0] = picture;
        q.Set(0, c.z, 26, 315, .265f * (1 - lit)).Set(1, alpha(veil, .777f)).Set(2, b.w, b.h, 12).Set(3, inner.x - b.x, inner.y - b.y, inner.w, inner.h);
        c.Effect(q);
    } else c.Fill(b, veil, 20);

    {
        const Clip card(c, {x, 452, cardW, 8});
        card.Shadow(modes, 8, 7, ink::k(.45f), {0, 4});
    }
    Tab(c, modes, 8, 8, true, raised);
    if (g.inside) {
        Line(c, x + 51.44f, 442.38f, "Internal", ink::t2, type::semi11), Line(c, x + 116.4f, 442.38f, "External", ink::t2, type::semi11);
        c.Fill({x + 106, 431, 1, 14}, ink::w(.06f));
    } else Line(c, middle + .4f, 442.38f, "External", ink::t2, type::semi11, .5f);

    const float date = std::max(88.f, c.Width(g.date, type::semi11) + 24);
    Tab(c, {middle - date / 2, top, date, 26}, 12, 8, false, ink::solid);
    const ImU32 strong = mix(ink::t2, ink::t1, sel);
    Line(c, middle, 97.36f, g.date, strong, type::semi11, .5f);
    Line(c, x + 38.6f, 342.35f, g.version, strong, type::digits12, .5f);
    Line(c, x + 171.35f, 342.35f, g.genre, strong, type::semi12, .5f);
    c.Fill({x + 20, 360, 170, 1}, ink::w(.055f));

    // the short name in a hexagon that rises when the game is chosen
    const float y = 336 - 4 * sel;
    const ImVec2 hexagon[]{{x + 81.25f, y - 16}, {x + 128.8f, y - 16}, {x + 141.4f, y}, {x + 128.8f, y + 16}, {x + 81.25f, y + 16}, {x + 68.6f, y}};
    Outline(c, hexagon, 8, mix(ink::w(.06f), look.tone, sel));
    Line(c, middle + .2f, y + 4.87f, g.tag, mix(ink::t2, look.ink, sel), type::bold13, .5f);

    Line(c, middle, 388.35f, g.name, ink::t1, type::bold14, .5f);
    const char* ready = running != i ? g.ready : since < joinsUntil ? "Запускается…" : "Запущена";
    Swap(c, c.Id("ready"), ready, change, [&](const Canvas& q, std::string_view text) { Line(q, middle, 409.37f, text, ink::t2, type::text115, .5f); });
}

// ---------------------------------------------------------------- the chosen game
void GamesPage::Details(const Canvas& c) {
    Pane(c, details, 20);
    Plate(c, {88, 524, 880, 144}, 16);
    c.Fill({528, 540, 1, 112}, ink::w(.06f)), c.Fill({754, 540, 1, 112}, ink::w(.06f));
    // the words of another game fade in over the old ones
    Swap(c, c.Id("what"), games[chosen].tag, change, [&](const Canvas& q, std::string_view tag) {
        const GameInfo* g = std::find_if(std::begin(games), std::end(games), [&](const GameInfo& a) { return tag == a.tag; });
        if (g == std::end(games)) return;
        float x = 103.94f + Line(q, 103.94f, 506.35f, g->name, ink::t1, type::bold17);
        const bool numbered = g->version[0] >= '0' && g->version[0] <= '9';
        if (numbered) Chip(q, x + 8.2f, 490.5f, "v" + std::string(g->version));
        const float state = q.Width(g->state, type::semi11) + 16;
        Chip(q, 951.65f - state, 490.5f, g->state, ink::t1);
        if (std::string_view(g->date) != g->state) Line(q, 951.5f - state - 8, 504.39f, g->date, ink::t2, type::text12, 1);
        Line(q, 103.93f, 554.84f, g->title, ink::t1, type::semi14);
        for (int k = 0; k < 3; k++) {
            Icon(q, 113.12f, 580.12f + 27 * float(k), lnc::sealCheck, ink::t2, 18);
            Line(q, 133.86f, 585.85f + 27 * float(k), g->points[k], ink::t1, type::text14);
        }
    });
    Line(c, 543.88f, 555.33f, "Подключение", ink::t1, type::semi14);
    const bool inside = games[chosen].inside;
    Swap(c, c.Id("how"), mode[chosen] == 0 ? "Меню рисуется прямо\nвнутри игры" : "Меню рисуется в окне\nповерх игры", change, [&](const Canvas& q, std::string_view text) { Lines(q, 543.86f, 576.86f, text, 17, ink::t2, type::text12); });
    static constexpr std::string_view both[]{"Internal", "External"};
    if (inside) Segments(c.In(chosen), c.Id("modes"), {544, 616, SegmentsWidth(c, both), 32}, both, mode[chosen]);
    else {
        int one = 0;
        Segments(c.In(chosen), c.Id("mode"), {544, 616, SegmentsWidth(c, {both + 1, 1}), 32}, {both + 1, 1}, one);
    }
    Launch(c, launch);
}
void GamesPage::Launch(const Canvas& c, Box place) {
    const GameInfo& g = games[chosen];
    const bool mine = running == chosen, going = mine && since < joinsUntil;
    const std::string head = !mine ? g.head : Phase(since);
    Swap(c, c.Id("head"), head, change, [&](const Canvas& q, std::string_view text) { Line(q, 769.86f, 555.33f, text, ink::t1, type::semi14); });
    const char* text = !mine ? g.text : going ? "Не закрывай Fluensia, это\nпара секунд" : "Меню уже в игре. Если пропало\n— перезапусти";
    Swap(c, c.Id("text"), text, change, [&](const Canvas& q, std::string_view words) { Lines(q, 769.82f, 576.86f, words, 17, ink::t2, type::text12); });
    // the bar takes the place of the button
    const float p = c.Go(c.Id("going"), going, change);
    if (p < 1) {
        const Canvas q = c.Fade(1 - p).Dead(going);
        const bool again = mine && !going, waits = !g.open, blocked = running >= 0 && !mine && since < joinsUntil;
        const std::string_view name = again ? "Перезапустить" : g.button;
        if (Capsule(q, c.Id("start"), place, name, again ? &lnc::refreshSquare : waits ? &lnc::clock : &lnc::bolt, again || waits ? Tone::Neutral : Tone::Accent, !blocked)) {
            if (waits) ShowToast(*c.ctx, "Сообщим, когда " + std::string(g.name) + " откроется", &lnc::sealCheck);
            else Run(chosen);
        }
    }
    if (p > 0) {
        Bar(c.Fade(p), {place.x, place.y + 14, 134, 12}, bar, since);
        Percent(c.Fade(p), c.Id("percent"), 952.2f, place.y + 24.8f, Shown(since), ink::t1, type::mono12);
    }
}

// ---------------------------------------------------------------- the start
void GamesPage::Progress(const Canvas& stage) {
    const Canvas c = stage.In("progress");
    const bool shown = running >= 0 && since > 0 && !started;
    const float p = c.Go(c.Id("seen"), shown, look.motion ? arrive : Way{0, ease::cssOut}), t = since;
    if (running < 0) return;
    Advance(c.ctx->dt), started = t >= leavesAt;
    if (p <= 0) return;
    // when the start is done the card begins to go, but the last words bring it back
    const float frame = (t - joinsUntil) * 60, dip = look.motion ? unit(1 - std::abs(frame / 8 - 1)) : 0, sink = 29.4f * ease::inOut(frame < 8 ? std::pow(dip, 1.25f) : dip);
    const Canvas q = c.At(0, 114 * (1 - p) + sink).Moving(p < 1 || dip > 0).Fade(p * (1 - .3f * ease::cssOut(dip)));
    const Box b{320.4f, 582, 360, 94};
    Cover(q, b, 20);
    const Clip in(q, b);
    const bool done = t >= joinsUntil + .05f;
    const float mark = in.Go(c.Id("mark"), done, change);
    if (mark < 1) Icon(in.Fade(1 - mark), 345, 617.12f, lnc::bolt, ink::t1, 18);
    if (mark > 0) Icon(in.Fade(mark), 345, 617.12f, lnc::sealCheck, ink::t1, 18);
    Line(in, 365.91f, 612.85f, games[running].name, ink::t1, type::semi14);
    // meanwhile the old words run ahead, the new ones and the number stand still
    const auto words = [](const Canvas& k, std::string_view text) { Line(k, 365.93f, 631.85f, text, ink::t2, type::text12); };
    if (dip <= 0) Swap(in, c.Id("phase"), Phase(t - .05f), change, words);
    else if (frame < 7) words(in.At(0, .3f * sink), Phase(joinsUntil - 1));
    else if (c.ctx->texts[c.Id("phase")] = Phase(t); frame > 10) words(in.At(0, -sink).Fade(unit((frame - 10) / 4)), Phase(t));
    // it comes later than the card and from further up
    const float late = std::min(94.f, 29.2f * std::pow(.72f, t * 60 - 17));
    const bool early = t < 14 / 60.f;
    Percent(in.At(0, early ? -32 : -sink).Moving(late > .1f), c.Id("percent"), 663.7f, 621.9f, Shown(t), ink::t1, type::mono13, late);
    Bar(in, {336, 648, 328, 12}, bar, t);
}
} // namespace fluensia
