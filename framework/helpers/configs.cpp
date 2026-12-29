#include "../headers/configs.hpp"
#include "../headers/host.hpp"
#include "../settings/layout.hpp"
#include "../settings/motion.hpp"
#include "../settings/plural.hpp"
#include "../settings/workshop_content.hpp"
#include "../headers/pane.hpp"
#include "../headers/rows.hpp"
#include "../headers/icons.hpp"
#include <chrono>
#include <ctime>

namespace fluensia {
namespace {
using namespace layout;
constexpr float headY = 30.3f, toolY = 74, listTop = 133, detailH = 134, plateGap = 4;
constexpr float saveX = 533.7f, dotsX = 561.7f, metaRight = 509.5f, nameX = 264, iconX = 246;
constexpr float round8 = -8, round7 = -7, tagPad = 8.4f, large = 14;
constexpr ImU32 danger = hex(0xFF8F94, .95f);
constexpr motion::Swing slide{.3f, .86f}, glide{.37f, .88f}, pill{.3f, .86f}, rise{.35f, .84f};
constexpr motion::Pace fade{.15f, ease::cssOut}, dissolve{.21f, ease::cssOut}, turnPage{.163f, ease::cssOut}, comes{.23f, ease::cssOut}, goes{.226f, ease::cssOut};
constexpr float sayFor = 1.79f, behind = 1.5f / 60, turnLate = 2.5f / 60;     // seconds: a message stays; rows come and go after the others began to glide; the details follow the chosen row

constexpr const char* months[]{"янв", "фев", "мар", "апр", "мая", "июн", "июл", "авг", "сен", "окт", "ноя", "дек"};

// The groups below the list and the details move as those of other pages, but they are seen later: rises and shows are the seconds
// after which both begin
struct Below : Arrival {
    Below(const Canvas& c, float rises, float shows, float age, Box b) : Arrival(c, b, At(age - rises, age - shows)) {}

private:
    static State At(float moves, float fades) {
        const float left = 1 - ease::cssOut(unit(moves / .3f));
        return {ease::cssOut(unit(fades / .23f)), 0, 1 - .04f * left, {0, 5.9f * left}};
    }
};

// a button with an icon before the text; both have their own place
bool Labelled(const Canvas& c, ImGuiID id, Box b, const Shape& shape, float iconAt, std::string_view text, float textAt, float size, bool accent) {
    const bool click = c.Click(id, b);
    const float over = c.Go(sub(id, 1), c.Hot(b) && !Held(c, id) ? 1.f : 0.f, motion::hover);
    const ImU32 ink = accent ? look.ink : Ink(lerp(.62f, 1, over));
    const Give k(c, id, b);
    k.Fill(b, accent ? mix(look.tone, look.Lit(), over) : Ink(.08f + .035f * over), b.h > 26 ? round8 : round7);
    k.Symbol(b.x + iconAt, b.Center().y, shape, ink, 20);
    k.Text(b.x + textAt, b.Center().y, Word(text), ink, fGroup, 0, size);
    return click;
}
float Tag(const Canvas& c, float x, float y, std::string_view text, float fill, float ink, float align = 0) {
    text = Word(text);
    const float w = c.Width(text, fSmall) + 2 * tagPad;
    c.Fill({x - w * align, y - 9, w, 18}, Ink(fill), -5);
    c.Text(x - w * align + tagPad, y, text, Ink(ink), fSmall);
    return w;
}
} // namespace

Configs::Configs() {
    const auto put = [&](const char* title, const char* from, Day day, int count, std::vector<const char*> parts, bool shared) {
        Config v;
        v.key = ++last, v.name = title, v.from = from, v.day = day, v.count = count, v.parts = std::move(parts), v.shared = shared;
        list.push_back(std::move(v));
    };
    put("Legit", "", {13, 10}, 101, {"Анти-аим", "Прочее", "Рейдж"}, false);
    put("Rage", "", {14, 10}, 105, {"Анти-аим", "Прочее", "Легит"}, false);
    put("Турнир", "", {3, 10}, 14, {"Легит", "Вид"}, true);
    put("HvH от друга", "kirill", {28, 9}, 97, {"Рейдж", "Анти-аим", "Игроки"}, true);
    put("Тихий", "", {1, 9}, 32, {"Легит", "Прочее"}, false);
    put("Старый HvH", "", {20, 8}, 88, {"Рейдж", "Анти-аим"}, false);
    put("Legit копия · копия", "импорт", {13, 10}, 101, {"Анти-аим", "Прочее", "Рейдж"}, true);
    put("Конфиг 10", "", {13, 10}, 101, {"Анти-аим", "Прочее", "Рейдж"}, false);
    put("Конфиг 11", "", {14, 10}, 103, {"Анти-аим", "Легит", "Вид"}, false);
    put("Legit копия", "", {13, 10}, 101, {"Анти-аим", "Прочее", "Рейдж"}, false);
    bin.push_back(std::move(list.back())), list.pop_back();
    bin[0].left = 6;
    groups = {{"Автоматически", {Toggle(&icon::logout, "Сохранять при выходе", true), Toggle(&icon::clock, "Загружать последний", true)}},
              {"Облако", {Toggle(&icon::cloud, "Синхронизация"), Choose(Row::Plain, &icon::refresh, "Обновить сейчас", 0, {}).Rest()}}};
    const auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    if (std::tm t{}; !localtime_s(&t, &now)) today = {t.tm_mday, t.tm_mon};
}
bool Configs::Start(Gpu&, Context&) {
    AddWords({{"Все", "All"}, {"Мои", "Mine"}, {"Общие", "Shared"}, {"Автосохранение", "Autosave"}, {"Новый", "New"}, {"Список", "List"}, {"Корзина", "Bin"}, {"Выбран", "Chosen"}, {"Активный", "Active"},
              {"Загрузить", "Load"}, {"Загружен", "Loaded"}, {"Восстановить", "Restore"}, {"Дублировать", "Duplicate"}, {"Поделиться", "Share"}, {"Не делиться", "Stop sharing"}, {"Переименовать", "Rename"}, {"Удалить", "Delete"},
              {"Автоматически", "Automatic"}, {"Сохранять при выходе", "Save on exit"}, {"Загружать последний", "Load the last one"}, {"Облако", "Cloud"}, {"Синхронизация", "Synchronisation"}, {"Обновить сейчас", "Update now"},
              {"импорт", "import"}, {"Импорт конфига", "Import a config"}, {"Код или название", "Code or name"}, {"Импортировать", "Import"}, {"Конфиг", "Config"}, {"копия", "copy"}, {"Здесь пока пусто", "Nothing here yet"}, {"Создайте или импортируйте конфиг", "Create or import a config"},
              {"функция", "function"}, {"функции", "functions"}, {"функций", "functions"}, {"ещё", "still"}, {"дн.", "d"},
              {"янв", "Jan"}, {"фев", "Feb"}, {"мар", "Mar"}, {"апр", "Apr"}, {"мая", "May"}, {"июн", "Jun"}, {"июл", "Jul"}, {"авг", "Aug"}, {"сен", "Sep"}, {"окт", "Oct"}, {"ноя", "Nov"}, {"дек", "Dec"},
              {"«%s» сохранён", "“%s” saved"}, {"Загружен «%s»", "“%s” loaded"}, {"Создан «%s»", "“%s” created"}, {"«%s» импортирован", "“%s” imported"}, {"«%s» скопирован", "“%s” duplicated"}, {"«%s» теперь в общих", "“%s” is shared now"},
              {"«%s» больше не общий", "“%s” is private again"}, {"Новое название: «%s»", "New name: “%s”"}, {"«%s» в корзине", "“%s” is in the bin"}, {"«%s» восстановлен", "“%s” restored"}, {"Корзина очищена", "The bin is empty"},
              {"Облако: всё обновлено", "Cloud: up to date"}});
    return true;
}
void Configs::Bind(std::vector<Row*> rows) { functions = std::move(rows), first = 0, first = Count() - 100, print = Print(); }

// ---------------------------------------------------------------- what happens to them
int Configs::Count() const { return int(std::ranges::count_if(functions, [](const Row* r) { return r->kind == Row::Toggle && r->on; })) - first; }
uint64_t Configs::Print() const {
    uint64_t h = 14695981039346656037ull;
    const auto add = [&](uint64_t v) { h = (h ^ v) * 1099511628211ull; };
    for (const Row* r : functions) add(uint64_t(std::bit_cast<uint32_t>(r->value)) << 32 | uint64_t(r->choice) << 1 | uint64_t(r->on)), add(uint64_t(r->many) << 32 | r->paint.First());
    return h;
}
std::string Configs::Text(Day d) const { return Format("%d %s", d.day, std::string(Word(months[d.month])).c_str()); }
std::string Configs::Remark(const Config& v) const {
    return Format("%s · %s · %d %s", userName, Text(v.day).c_str(), v.count, std::string(Plural(v.count, "функция", "функции", "функций")).c_str());
}
Configs::Config* Configs::Get(int key) {
    const auto at = std::ranges::find_if(list, [&](const Config& v) { return v.key == key && !v.gone; });
    return at == list.end() ? nullptr : &*at;
}
std::string Configs::Free(const std::string& wanted) const {
    const auto taken = [&](const std::string& t) { return std::ranges::any_of(list, [&](const Config& v) { return !v.gone && v.name == t; }); };
    if (!taken(wanted)) return wanted;
    for (int n = 2;; n++) if (const auto t = Format("%s %d", wanted.c_str(), n); !taken(t)) return t;
}
Configs::Config& Configs::Add(Config v, size_t at) {
    v.key = ++last, v.fresh = true, v.gone = false;
    chosen = v.key;
    if (!Fits(v)) filter = 0;
    reveal = at >= list.size();
    return *list.insert(list.begin() + std::ptrdiff_t(std::min(at, list.size())), std::move(v));
}
void Configs::New() {
    int n = 0;
    for (const auto* all : {&list, &bin}) for (const auto& v : *all) if (v.name.starts_with("Конфиг ")) n = std::max(n, std::atoi(v.name.c_str() + std::strlen("Конфиг ")));
    Config v;
    v.name = Format("%s %d", std::string(Word("Конфиг")).c_str(), n + 1), v.day = today, v.count = functions.empty() ? 100 : Count(), v.parts = {"Легит", "Игроки", "Прочее"};
    for (const Row* r : functions) v.values.push_back({r->value, r->on, true, r->choice, r->many, r->paint});
    const Config& made = Add(std::move(v), list.size());
    Say("Создан «%s»", made.name, icon::plus);
    Name(made.key);
}
void Configs::Import() {
    if (code.empty()) return;
    Config v;
    v.name = Free(std::exchange(code, {})), v.from = "импорт", v.day = today, v.count = 64, v.parts = {"Легит", "Вид", "Игроки"}, v.shared = true;
    Say("«%s» импортирован", Add(std::move(v), list.size()).name, icon::import);
}
void Configs::Copy(int key) {
    const Config* v = Get(key);
    if (!v) return;
    Config made = *v;
    const std::string copy(Word("копия"));
    made.name = Free(v->name + (v->name.find(copy) == std::string::npos ? " " : " · ") + copy), made.from.clear(), made.shared = false, made.day = today;
    Say("«%s» скопирован", v->name, icon::copy);
    Add(std::move(made), size_t(v - list.data()) + 1);
}
void Configs::Save(Config& v) {
    v.day = today, v.count = functions.empty() ? 100 : Count(), v.values.clear();
    for (Row* r : functions) {
        v.values.push_back({r->value, r->on, true, r->choice, r->many, r->paint});
        if (v.key == active) r->Keep();                     // the rows stand as they are saved now
    }
    if (v.key == active) still = -1;
    Say("«%s» сохранён", v.name, icon::save, Format(" · %d %s", v.count, std::string(Plural(v.count, "функция", "функции", "функций")).c_str()));
}
void Configs::Load(Config& v) {
    active = v.key;
    for (size_t i = 0; i < std::min(v.values.size(), functions.size()); i++) functions[i]->start = v.values[i], functions[i]->Back();
    print = Print(), still = -1;
    Say("Загружен «%s»", v.name, icon::checkCircle);
}
void Configs::Share(Config& v) {
    v.shared = !v.shared;
    Say(v.shared ? "«%s» теперь в общих" : "«%s» больше не общий", v.name, icon::share);
}
void Configs::Name(int key) {
    if (const Config* v = Get(key)) naming = key, nameAge = 0, name = v->name;
}
void Configs::Delete(int key) {
    Config* v = Get(key);
    if (!v) return;
    Config old = *v;
    old.key = ++last, old.fresh = true, old.left = 7;
    v->gone = true;
    if (active == key) active = 0;
    if (chosen == key) {                                    // the one below it, or the last one
        chosen = 0;
        for (auto& other : list) if (Fits(other)) if (chosen = other.key; &other > v) break;
    }
    Say("«%s» в корзине", old.name, icon::trash);
    bin.insert(bin.begin(), std::move(old));
}
void Configs::Restore(int key) {
    const auto at = std::ranges::find(bin, key, &Config::key);
    if (at == bin.end() || at->gone) return;
    Config v = *at;
    at->gone = true;
    v.name = Free(v.name);
    Say("«%s» восстановлен", Add(std::move(v), list.size()).name, icon::restore);
}
void Configs::Say(const char* words, const std::string& about, const Shape& shape, const std::string& more) {
    const std::string form(Word(words));
    const size_t at = form.find("%s");
    said = (at == std::string::npos ? form : form.substr(0, at) + about + form.substr(at + 2)) + more;
    sign = &shape, saidAge = 0, saidNew = true;
}
void Configs::Step(float dt) {
    if (functions.empty()) return;
    if (const auto now = Print(); now != print) print = now, still = 0;
    else if (still >= 0) still += dt;
    if (Config* v = keeps && still > 1 ? Get(active) : nullptr) Save(*v);
}
void Configs::Command(const std::vector<std::string>& w) {
    if (w.size() < 3) return;
    const int n = std::atoi(w[2].c_str());
    Config* v = n >= 0 && n < int(list.size()) ? &list[size_t(n)] : nullptr;
    if (w[1] == "filter") filter = std::clamp(n, 0, 2);
    if (w[1] == "pick" && v) chosen = v->key;
    if (w[1] == "load" && v) Load(*v);
    if (w[1] == "save" && v) Save(*v);
    if (w[1] == "scroll") scroll = float(std::atof(w[2].c_str()));
    if (w[1] == "today" && w.size() > 3) today = {n, std::clamp(std::atoi(w[3].c_str()), 0, 11)};
}

// ---------------------------------------------------------------- the page
Configs::Seat Configs::Place(const Canvas& c, ImGuiID id, Config& v, bool here, float goal) {
    if (v.fresh) c.Put(sub(id, 1), 0), v.fresh = false;
    // rows that stay glide to their new place, those that come or go fade where they are
    if (here && c.Seen(sub(id, 1), 1) <= 0) c.ctx->springs[sub(id, 2)] = {goal, 0, goal};
    Seat s;
    s.shown = c.Go(sub(id, 1), here ? 1.f : 0.f, dissolve);
    if (auto& m = c.ctx->moves[sub(id, 1)]; m.t == 0) m.t = -behind / dissolve.seconds;
    s.y = here ? motion::Swung(c, sub(id, 2), goal, glide) : c.ctx->springs[sub(id, 2)].x;
    return s;
}
void Configs::Head(const Canvas& c) {
    const Box in = Box::Around({836.3f, headY}, 28, 28), make{862.5f, headY - 14, 101.5f, 28};
    const ImGuiID window = c.Id("import box");
    const bool open = c.IsOpen(window);
    if (IconButton(c, c.Id("import"), in.Center().x, headY, icon::import, open ? 1.f : .69f, 20, 28, open ? .115f : .08f)) OpenImport(c, window, in);
    if (Labelled(c, c.Id("new"), make, icon::plus, 24.2f, "Новый", 40.2f, large, true)) New();
}
void Configs::Tools(const Canvas& c) {
    static constexpr const char* words[]{"Все", "Мои", "Общие"};
    constexpr float h = 28, pad = 2;
    Box part[3];
    float x = columnL + pad;
    for (int i = 0; i < 3; i++) part[i] = {x, toolY - h / 2 + pad, c.Width(Word(words[i]), fGroup) + 20, h - 2 * pad}, x += part[i].w + pad;
    c.Fill({columnL, toolY - h / 2, x - columnL, h}, Ink(.08f), round8);
    for (int i = 0; i < 3; i++) if (c.Click(c.Id("filter", i), part[i].Grow(pad / 2, pad))) filter = i;
    // every word has its own width: the mark changes it on the way
    const float left = motion::Swung(c, c.Id("mark"), part[filter].x, pill), wide = motion::Swung(c, c.Id("mark width"), part[filter].w, pill);
    c.Fill({left, part[0].y, wide, part[0].h}, look.tone, round7);
    for (int i = 0; i < 3; i++) {
        const float over = c.Go(c.Id("filter over", i), i != filter && c.Hot(part[i]) ? 1.f : 0.f, motion::hover), on = c.Go(c.Id("filter on", i), i == filter ? 1.f : 0.f, motion::dim);
        c.Text(part[i].Center().x, toolY, Word(words[i]), mix(Ink(lerp(.66f, 1, over)), look.ink, on), fGroup, .5f);
    }
    const Box box{x + 12.2f, toolY - h / 2, 204, h};
    const ImGuiID id = c.Id("keeps");
    CardPane(c, box, round8);
    Switch(c, id, box.Right() - 8, toolY, keeps);
    if (c.Click(c.Id("keeps box"), box)) keeps = !keeps;
    const float on = c.Go(sub(id, 90), keeps ? 1.f : 0.f, motion::flip), over = c.Go(sub(id, 91), c.Hot(box) ? 1.f : 0.f, motion::hover);
    c.Symbol(box.x + 21, toolY, icon::refresh, Ink(lerp(.62f, 1, std::max(on, over))), 20);
    c.Text(box.x + 38.5f, toolY, Word("Автосохранение"), Ink(lerp(.62f, 1, on)), fRow);
}

void Configs::OpenRow(const Canvas& c, ImGuiID id, Box b, int key) {
    constexpr float w = 196, line = 30, pad = 4, gap = 9;
    OpenUnder(c, id, b, w, 4 * line + gap + 2 * pad, [this, key](Canvas& p, Popup&) {
        const Config* v = Get(key);
        const struct { const Shape* icon; const char* text; } rows[]{{&icon::copy, "Дублировать"}, {&icon::share, v && v->shared ? "Не делиться" : "Поделиться"}, {&icon::pencil, "Переименовать"}, {&icon::trash, "Удалить"}};
        int pick = -1;
        for (int i = 0; i < 4; i++) {
            const Box l{pad, pad + line * float(i) + (i == 3 ? gap : 0), w - 2 * pad, line};
            const float over = p.Go(p.Id("over", i), p.Hot(l) ? 1.f : 0.f, motion::hover), y = l.Center().y;
            const ImU32 ink = i == 3 ? danger : Ink(lerp(.62f, 1, over));
            p.Fill(l, i == 3 ? alpha(danger, .1f * over) : Ink(.05f * over), round8);
            p.Symbol(22, y, *rows[i].icon, ink, 20);
            p.Text(38, y, Word(rows[i].text), ink, fRow);
            if (p.Click(p.Id("pick", i), l)) pick = i;
        }
        Divider(p, 10, pad + 3 * line + gap / 2, w - 20);
        if (pick < 0) return;
        p.ctx->Close(p.seed);
        if (pick == 0) Copy(key);
        if (pick == 1) if (Config* one = Get(key)) Share(*one);
        if (pick == 2) Name(key);
        if (pick == 3) Delete(key);
    });
}
void Configs::OpenImport(const Canvas& c, ImGuiID id, Box b) {
    constexpr float w = 244, pad = 10;
    OpenUnder(c, id, b, w, 112, [this](Canvas& p, Popup& me) {
        p.Text(pad + 2, 20, Word("Импорт конфига"), Ink(1), fRow);
        const Box field{pad, 36, w - 2 * pad, 28}, go{pad, 74, w - 2 * pad, 28};
        p.Fill(field, Ink(.08f + .035f * p.Go(p.Id("over"), p.Hot(field) ? 1.f : 0.f, motion::hover)), round8);
        if (me.age < .03f && me.open) ImGui::SetKeyboardFocusHere();
        p.Field(p.Id("code"), {field.x + 10, field.y, field.w - 20, field.h}, code, Word("Код или название"), Ink(1), Ink(.38f), fRow, 0, 48);
        const bool enter = ImGui::IsItemDeactivated() && ImGui::IsKeyPressed(ImGuiKey_Enter, false);
        if (PushButton(p.Fade(p.Go(p.Id("ready"), code.empty() ? .45f : 1.f, motion::dim)).Dead(code.empty()), p.Id("go"), go, "Импортировать", Tint::Accent) || (enter && !code.empty())) Import(), p.ctx->Close(p.seed);
    });
}

void Configs::Line(const Canvas& c, Config& v, float y, float line) {
    const ImGuiID id = c.Id("row", v.key);
    const float mid = y + rowH / 2;
    const Box plate{columnL + plateGap, y, columnW - 2 * plateGap, rowH};
    const float over = c.Go(sub(id, 3), c.Hot(plate) ? 1.f : 0.f, motion::hover), on = c.Go(sub(id, 4), chosen == v.key ? 1.f : 0.f, motion::hover);
    const float shown = c.Go(sub(id, 5), active == v.key ? 1.f : 0.f, fade), lit = std::max(over, on);
    Divider(c.Fade(line), columnL + 14, y, columnW - 28);
    c.Fill(plate, Ink(std::max(.031f * over, .065f * on)), -10);

    const ImGuiID window = sub(id, 9);
    const bool open = c.IsOpen(window);
    if (IconButton(c, sub(id, 7), saveX, mid, icon::save)) Save(v);
    if (IconButton(c, sub(id, 8), dotsX, mid, icon::dots, open ? 1.f : .6f, 20, 24, open ? .08f : 0.f)) OpenRow(c, window, Box::Around({dotsX, mid}, 24, 24), v.key);
    c.Symbol(iconX, mid, v.from.empty() ? icon::file : icon::users3, Ink(lerp(.6f, 1, lit)), 20);

    const float meta = metaRight - c.Text(metaRight, mid, (v.from.empty() ? "" : std::string(Word(v.from)) + " · ") + Text(v.day), Ink(.38f), fHint, 1);
    float end = meta - 12;
    if (shown > 0) end -= shown * (Tag(c.Fade(shown), end, mid, "Активный", .08f, 1, 1) + 10);
    if (naming != v.key) {
        c.Text(nameX, mid, c.Fit(v.name, end - nameX, fRow), Ink(1), fRow);
        if (c.Click(id, plate)) chosen = v.key;
        return;
    }
    const Box field{nameX - 8, mid - 13, end - nameX + 8, 26};
    c.Fill(field, Ink(.09f), round7);
    if (!nameAge) ImGui::SetKeyboardFocusHere();
    c.Field(sub(id, 10), {nameX, field.y, field.w - 16, field.h}, name, v.name, Ink(1), Ink(.38f), fRow, ImGuiInputTextFlags_AutoSelectAll, 32);
    if ((nameAge += c.ctx->dt) < .15f || ImGui::IsItemActive()) return;
    naming = 0;
    if (!name.empty() && name != v.name) v.name = Free(name), Say("Новое название: «%s»", v.name, icon::pencil);
}
void Configs::List(const Canvas& c, float top) {
    int rows = 0;
    for (const auto& v : list) rows += Fits(v);
    const float h = motion::Swung(c, c.Id("list height"), 2 * cardPad + rowH * float(std::max(rows, 1)), slide);
    GroupTitle(c, columnL + 14, top - titleUp, "Список");
    CardBox(c, {columnL, top, columnW, h});
    const float empty = c.Go(c.Id("none"), rows ? 0.f : 1.f, fade);
    if (empty > 0) c.Text(columnL + 14, top + cardPad + rowH / 2, Word("Здесь пока пусто"), Ink(.62f * empty), fRow);
    int place = 0;
    float above = 1;                                        // the row before is chosen: no line between them
    for (auto& v : list) {
        const bool here = Fits(v);
        const ImGuiID id = c.Id("row", v.key);
        const Seat s = Place(c, id, v, here, rowH * float(place));
        const float on = c.Seen(sub(id, 4), chosen == v.key ? 1.f : 0.f);
        // the first one has no line
        const float line = c.Go(sub(id, 6), here && !place ? 0.f : 1.f, fade) * (1 - std::max(above, on));
        if (s.shown > 0) Line(c.Fade(s.shown).Dead(!here).Glide(false, s.shown < 1 || s.y != rowH * float(place)), v, top + cardPad + s.y, line);
        if (here) place++, above = on;
    }
    std::erase_if(list, [&](const Config& v) { return v.gone && c.Seen(sub(c.Id("row", v.key), 1)) <= 0; });
}
void Configs::Bin(const Canvas& stage, float top) {
    int rows = 0;
    for (const auto& v : bin) rows += !v.gone;
    const float all = stage.Go(stage.Id("bin"), rows ? 1.f : 0.f, fade), h = motion::Swung(stage, stage.Id("bin height"), 2 * cardPad + rowH * float(std::max(rows, 1)), slide);
    if (all > 0) {
        const Canvas c = stage.Fade(all).Dead(!rows);
        GroupTitle(c, columnL + 14, top - titleUp, "Корзина");
        if (IconButton(c, c.Id("empty"), dotsX, top - titleUp + 1.2f, icon::trash)) {
            for (auto& v : bin) v.gone = true;
            Say("Корзина очищена", {}, icon::trash);
        }
        CardBox(c, {columnL, top, columnW, h});
        int place = 0;
        for (auto& v : bin) {
            const ImGuiID id = c.Id("old", v.key);
            const Seat s = Place(c, id, v, !v.gone, rowH * float(place));
            const Canvas k = c.Fade(rows ? s.shown : 1).Dead(v.gone);
            const float y = top + cardPad + s.y, mid = y + rowH / 2;
            const Box plate{columnL + plateGap, y, columnW - 2 * plateGap, rowH}, back{456.5f, mid - 12, columnL + columnW - 14 - 456.5f, 24};
            const float over = k.Go(sub(id, 3), k.Hot(plate) ? 1.f : 0.f, motion::hover);
            if (!v.gone && place++) Divider(k, columnL + 14, y, columnW - 28);
            k.Symbol(iconX, mid, icon::trash, Ink(lerp(.36f, .62f, over)), 20);
            const float w = k.Text(back.x - 12, mid, Format("%s %d %s", std::string(Word("ещё")).c_str(), v.left, std::string(Word("дн.")).c_str()), Ink(.38f), fHint, 1);
            k.Text(nameX, mid, k.Fit(v.name, back.x - 24 - w - nameX, fRow), Ink(.62f), fRow);
            if (Labelled(k, sub(id, 4), back, icon::restore, 14, "Восстановить", 28.4f, 12, false)) Restore(v.key);
        }
    }
    std::erase_if(bin, [&](const Config& v) { return v.gone && (all <= 0 || stage.Seen(sub(stage.Id("old", v.key), 1)) <= 0); });
}

void Configs::Card(const Canvas& c, float top, Config* v) {
    const float x = columnR + 14, right = columnR + columnW - 14;
    if (!v) return (void)c.Text(x, top + detailH / 2, Word("Создайте или импортируйте конфиг"), Ink(.62f), fRow);
    const ImGuiID id = c.Id("card", v->key);
    const float on = c.Go(sub(id, 1), active == v->key ? 1.f : 0.f, fade);
    c.Fill({columnR, top, columnW, detailH}, Ink(.034f * on), -14);
    float end = right;
    if (on > 0) end -= Tag(c.Fade(on), right, top + 23, "Активный", .08f, 1, 1) + 10;
    c.Text(x, top + 23, c.Fit(v->name, end - x, fRow), Ink(1), fRow);
    c.Text(x, top + 44.2f, Remark(*v), Ink(.61f), fHint);
    float at = x;
    for (const char* part : v->parts) at += Tag(c, at, top + 71.2f, part, .07f, .67f) + 6;

    const Box go{x, top + 92, 264, 28};
    if (on < 1 && c.Click(sub(id, 2), go) && active != v->key) Load(*v);
    const float over = c.Go(sub(id, 3), active != v->key && c.Hot(go) && !Held(c, sub(id, 2)) ? 1.f : 0.f, motion::hover);
    {
        const Give k(c, sub(id, 2), go);
        k.Fill(go, mix(mix(look.tone, look.Lit(), over), Ink(.09f), on), round8);
        k.Text(go.Center().x, go.Center().y, Word("Загрузить"), alpha(look.ink, 1 - on), fGroup, .5f, large);
        k.Text(go.Center().x, go.Center().y, Word("Загружен"), Ink(.6f * on), fGroup, .5f, large);
    }
    if (IconButton(c, sub(id, 4), 900, go.Center().y, icon::save, .69f, 20, 28, .08f)) Save(*v);
    if (IconButton(c, sub(id, 5), 936, go.Center().y, icon::share, v->shared ? 1.f : .69f, 20, 28, .08f)) Share(*v);
}
void Configs::Details(const Canvas& c, float top) {
    GroupTitle(c, columnR + 14, top - titleUp, "Выбран");
    CardBox(c, {columnR, top, columnW, detailH});
    const ImGuiID id = c.Id("details");
    if (chosen != shownKey && (turnWait += c.ctx->dt) > turnLate) before = std::exchange(shownKey, chosen), turnWait = 0, c.Put(id, 0), c.Go(id, 1, turnPage);
    const float t = c.Go(id, 1, turnPage);
    if (t < 1) Card(c.Fade(1 - t).Dead(), top, Get(before));
    Card(c.Fade(t), top, Get(shownKey));
}

void Configs::Toast(const Canvas& stage) {
    if (!sign) return;
    const Canvas c = stage.In("toast");
    const ImGuiID shownId = c.Id("shown"), up = c.Id("up"), wide = c.Id("wide"), words = c.Id("words");
    saidAge += c.ctx->dt;
    const float w = c.Width(said, fGroup, 13) + 54.2f;
    if (saidNew) {
        saidNew = false;
        if (c.Seen(shownId) <= 0) c.Put(shownId, 0), c.Put(words, 1), c.ctx->springs[up] = {11.4f, 0, 0}, c.ctx->springs[wide] = {w, 0, w};
        else c.Put(words, 0);
    }
    const bool on = saidAge < sayFor;
    const float shown = c.Go(shownId, on ? 1.f : 0.f, on ? comes : goes), y = motion::Swung(c, up, 0, rise) + (on ? 0 : 12.4f * (1 - shown));
    if (shown <= 0) return;
    const float wd = motion::Swung(c, wide, w, slide), text = c.Go(words, 1, fade);
    const Canvas k = c.At(menuW / 2 - wd / 2, 592 + y).Fade(shown).Moving(shown < 1 || y != 0);
    const Box b{0, 0, wd, 32};
    k.Shadow(b, 10, 14, hex(0, .35f), {0, 8});
    k.Fill(b, hex(0x222226), -10);
    k.Symbol(22, 16, *sign, Ink(text), 20);
    k.Text(38.2f, 16, said, Ink(text), fGroup, 0, 13);
}

void Configs::Draw(const Canvas& c, float age) {
    Head(c);
    {
        const Box view{sideW, clipTop, menuW - sideW, menuH - clipTop};
        const Clip in(c, view);
        const ImGuiID id = in.Id("scroll");
        const auto now = [&](const char* spring, float other) { const auto at = c.ctx->springs.find(c.Id(spring)); return at == c.ctx->springs.end() ? other : at->second.x; };
        const float binTop = listTop + now("list height", 2 * cardPad + rowH * float(list.size())) + cardGap, end = bin.empty() ? binTop - cardGap : binTop + now("bin height", 48);
        if (scroll >= 0) in.ScrollTo(id, scroll), scroll = -1;
        const float content = std::max(end + 16 - clipTop, view.h + .01f);          // also a page that fits gives way a little
        if (std::exchange(reveal, false)) in.Set(sub(id, 1), std::max(0.f, content + rowH - view.h - in.Get(id)) / .21f);
        const float at = in.Scroll(id, view, content);
        const Canvas k = in.At(0, -at).Moving(in.Scrolling(id));
        Tools(k), Details(k, listTop);                      // come with the page itself
        { const Part s(k, 0, age, CardArea(columnL, listTop, columnW, 368)); List(s, listTop); }
        float y = listTop + detailH + cardGap;
        for (int i = 0; i < int(groups.size()); i++) {
            const float h = CardHeight(groups[size_t(i)]);
            const Below s(k, .06f + .039f * float(i), .18f + .035f * float(i), age, CardArea(columnR, y, columnW, h));
            DrawGroup(s, columnR, y, groups[size_t(i)]);
            if (i && IconButton(s, s.Id("update"), columnR + columnW - 27.8f, y + cardPad + 1.5f * rowH, icon::refresh, .69f)) Say("Облако: всё обновлено", {}, icon::refresh);
            y += h + cardGap;
        }
        const float under = listTop + now("list height", 0) + cardGap;          // the list has moved in this frame
        { const Below s(k, .12f, .18f, age, CardArea(columnL, under, columnW, 48)); Bin(s, under); }
    }
    Toast(c);
}
} // namespace fluensia
