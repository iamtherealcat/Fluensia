#include "../headers/quick.hpp"
#include "../settings/workshop_motion.hpp"
#include "../headers/finder.hpp"
#include "../headers/games.hpp"
#include "../headers/launcher.hpp"
#include "../headers/pictures.hpp"
#include "../headers/posters.hpp"
#include "../headers/sheet.hpp"
#include "../headers/workshop_parts.hpp"

namespace fluensia {
const std::vector<SettingRow> settingRows{
    {"Тема", "Цвет неба за интерфейсом", "день закат ночь моно оформление", {96, 142, 540, 176}, true},
    {"Песочница", "Окно с небом на весь экран", "развернуть", {96, 327, 540, 60}, true},
    {"Акцент", "Цвет кнопок и выбранного", "оформление", {96, 386, 540, 60}, true},
    {"Панели", "Стекло с размытием или плотный цвет", "плотные", {96, 445, 540, 60}, true},
    {"Прозрачность", "Насколько тёмное стекло", "панели", {96, 507, 540, 88}, true},
    {"Размытие", "Сила размытия под стеклом", "панели", {96, 602, 540, 88}, true},
    {"Размер пикселя", "Мельче — облака плавнее", "небо облака", {96, 697, 540, 88}, true},
    {"Движение облаков", "Облака медленно плывут по небу", "", {96, 789, 540, 60}, true},
    {"Анимации интерфейса", "Плавные переходы между вкладками", "", {96, 848, 540, 60}, true},
    {"Сбросить оформление", "Вернуть вид по умолчанию", "сброс", {96, 598, 540, 60}, false},
    {"Режим по умолчанию", "Как Fluensia подключается к игре", "internal external запуск", {676, 142, 284, 102}, false},
    {"Закрывать после запуска", "Fluensia закроется сама", "", {676, 246, 284, 60}, false},
    {"Канал обновлений", "Stable надёжнее, в Beta новое раньше", "", {676, 309, 284, 102}, false},
    {"Сообщать об обновлениях", "Покажем, когда выйдет новая версия", "уведомления", {676, 414, 284, 74}, false},
};
namespace {
constexpr Box field{260, 116, 480, 52};
constexpr float listY = 172, most = 424, pad = 8, headH = 28, rowH = 48, groupGap = 6, nothingH = 156;
constexpr const char* groups[Destination::kinds]{"Страницы", "Игры", "Настройки", "Мастерская", "Помощь"};
const Shape* const pageIcons[]{&lnc::grid, &lnc::diamond, &lnc::document, &lnc::person, &lnc::gear};
const Shape* const kindIcons[kindCount]{&lnc::person, &lnc::crosshair, &lnc::cloud, &lnc::map, &lnc::carousel, &lnc::windowCode, &lnc::command, &lnc::swatches, &lnc::sound};

const std::vector<Destination>& Destinations() {
    static const std::vector<Destination> all = [] {
        std::vector<Destination> v{
            {Destination::Page, Launcher::Games, "Игры", "Выбор игры и запуск", "запустить старт"},
            {Destination::Page, Launcher::Workshop, "Мастерская", "Агенты, оружие, конфиги и темы", "дополнения модели скины lua js"},
            {Destination::Page, Launcher::Updates, "Обновления", "Что нового и твоя версия", "история версии"},
            {Destination::Page, Launcher::Account, "Аккаунт", "Подписка, ключ и устройства", "тариф продлить купить оплата hwid привязка выйти"},
            {Destination::Page, Launcher::Settings, "Настройки", "Оформление и запуск", "тема"}};
        for (int i = 0; i < gameCount; i++) v.push_back({Destination::Game, i, games[i].name, games[i].ready, std::string(gameShort[i]) + " " + games[i].genre});
        for (int i = 0; i < int(settingRows.size()); i++) {
            const auto& row = settingRows[size_t(i)];
            v.push_back({Destination::Setting, i, row.name, row.about, std::string(row.about) + " " + row.more});
        }
        const auto additions = Additions();
        for (int i = 0; i < int(additions.size()); i++) {
            const auto& a = additions[size_t(i)];
            const std::string about = std::string(kinds[a.kind].one) + " · " + gameLong[a.game];
            v.push_back({Destination::Addition, i, a.name, about, about + " " + kinds[a.kind].many + " " + gameShort[a.game] + " " + a.author});
        }
        v.push_back({Destination::Help, 0, "Нужна помощь?", "Написать в поддержку", "discord telegram вопрос"});
        return v;
    }();
    return all;
}
// what the same keys write in the other layout: "bgrs" are "игры"
std::string OtherLayout(std::string_view words) {
    static const std::string latin = "qwertyuiop[]asdfghjkl;'zxcvbnm,.";
    static const std::vector<std::string> cyrillic{"й", "ц", "у", "к", "е", "н", "г", "ш", "щ", "з", "х", "ъ", "ф", "ы", "в", "а", "п", "р", "о", "л", "д", "ж", "э", "я", "ч", "с", "м", "и", "т", "ь", "б", "ю"};
    std::string out;
    for (size_t i = 0; i < words.size();) {
        const size_t long_ = (words[i] & 0xe0) == 0xc0 ? 2 : 1;
        const std::string one(words.substr(i, long_));
        if (const size_t k = long_ == 1 ? latin.find(one) : std::string::npos; k != std::string::npos) out += cyrillic[k];
        else if (const auto c = std::ranges::find(cyrillic, one); c != cyrillic.end()) out += latin[size_t(c - cyrillic.begin())];
        else out += one;
        i += long_;
    }
    return out;
}
// how well the words fit, less is better; -1: not at all
int Fits(const Destination& p, const std::string& want) {
    const std::string name = Lower(p.name);
    const size_t found = name.find(want);
    if (found == 0) return 0;
    if (found != std::string::npos) return name[found - 1] == ' ' || name[found - 1] == '-' ? 1 : 2;
    return Lower(p.more).find(want) != std::string::npos ? 3 : -1;
}
// the caret stays for a while after a key, then it fades out and in again and again
float Blink(float t) {
    constexpr float stays = .66f, period = .945f, fade = .117f, off = .24f;
    if (t < stays) return 1;
    t = std::fmod(t - stays, period);
    return t < fade ? 1 - t / fade : unit((t - fade - off) / fade);
}
} // namespace

void QuickSearch::Open() {
    open = fresh = true;
    words.clear(), caret = 0, still = 0;
    Find();
}
void QuickSearch::Find() {
    asked = words, at = 0, entries.clear(), heads.clear();
    std::string want = Lower(words);
    while (!want.empty() && want.back() == ' ') want.pop_back();
    want.erase(0, std::min(want.find_first_not_of(' '), want.size()));
    std::vector<std::pair<int, const Destination*>> hits;
    const auto collect = [&](const std::string& text) {
        for (const auto& p : Destinations())
            if (const int fit = text.empty() ? (p.kind == Destination::Page || p.kind == Destination::Game ? 0 : -1) : Fits(p, text); fit >= 0) hits.push_back({p.kind * 4 + fit, &p});
    };
    collect(want);
    if (hits.empty()) collect(OtherLayout(want));
    std::ranges::stable_sort(hits, {}, &std::pair<int, const Destination*>::first);
    float y = pad;
    for (size_t i = 0; i < hits.size(); i++) {
        const auto* place = hits[i].second;
        if (i == 0 || hits[i - 1].second->kind != place->kind) y += i ? groupGap : 0, heads.push_back({groups[place->kind], y}), y += headH;
        entries.push_back({place, y}), y += rowH;
    }
    tall = hits.empty() ? nothingH : y + pad;
}

void QuickSearch::Draw(const Canvas& stage) {
    const Canvas c = stage.In("quick");
    if (open && words != asked) Find(), c.ScrollTo(c.Id("list"), 0);
    const float goal = std::min(tall, most);
    if (fresh || !look.motion) glide::Rest(c, c.Id("tall"), goal), glide::Rest(c, c.Id("plate"), entries.empty() ? pad : entries[size_t(at)].y);
    if (fresh) c.ScrollTo(c.Id("list"), 0), fresh = false;
    const Box list{field.x, listY, field.w, glide::fade.To(c, c.Id("tall"), goal)};
    Sheet(c, open, [&](const Canvas& q) {
        SheetCard(q, field), SheetCard(q, list);
        Field(q);
        List(q, list);
        if (!q.live) return;
        if (q.Press({0, 0, 1000, 700}) && !field.Has(q.Mouse()) && !list.Has(q.Mouse())) open = false;
        if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) open = false, c.ctx->taken = true;
    });
}
void QuickSearch::Field(const Canvas& c) {
    const float middle = field.Center().y;
    Icon(c, field.x + 26, middle, lnc::search, ink::w(.93f), 18);
    const Box clear = Box::Around({field.Right() - 26, middle}, 28, 28), line{field.x + 48, field.y, field.w - 108, field.h};
    bool emptied = false;
    if (!words.empty() && c.Click(c.Id("clear"), clear)) words.clear(), emptied = true;

    // it has the keyboard as long as it is there
    const ImGuiID id = c.Id("words");
    ImGui::PushID(int(id));
    const ImGuiID own = ImGui::GetID("##field");
    ImGui::PopID();
    if (emptied && ImGui::GetActiveID() == own) ImGui::ClearActiveID();
    else if (c.live && ImGui::GetActiveID() == 0) ImGui::SetKeyboardFocusHere();
    if (words.empty()) Centred(c, line.x, middle, "Страницы, игры, настройки, дополнения", ink::t3, type::text14);
    const std::string before = words;
    c.Field(id, line, words, "", ink::t1, 0, type::text14, 0, 32);
    int place = int(words.size());
    if (auto* state = ImGui::GetInputTextState(own); state && ImGui::GetActiveID() == own) place = std::min(place, state->GetCursorPos()), state->CursorAnim = 1;       // its own caret stays hidden
    if (place != caret || words != before) caret = place, still = 0;
    still += c.ctx->dt;
    const float x = line.x + (caret ? c.Width(std::string_view(words).substr(0, size_t(caret)), type::text14) + .6f : 0);
    c.Fill({x - 1, middle - 9, 2, 18}, alpha(look.tone, Blink(still)), 1);

    if (words.empty()) {
        const float wide = c.Width("esc", type::semi11) + 16;
        Chip(c, field.Right() - 18 - wide, middle - 10, "esc");
    } else Icon(c, clear.Center().x, middle, lnc::clear, ink::w(lerp(.58f, .9f, c.Go(c.Id("clear lit"), c.Hot(clear), glide::hover))), 16);
}
void QuickSearch::List(const Canvas& c, Box card) {
    if (entries.empty()) {
        const float x = card.Center().x, p = c.Tween(c.Id("nothing"), 1, .2f);
        const Clip part(c, card);
        const Canvas q = part.Fade(p);
        Icon(q, x, card.y + 46, lnc::search, ink::t3, 28);
        Line(q, x, card.y + 94, "Ничего не нашлось", ink::t1, type::semi14, .5f);
        Line(q, x, card.y + 116, "Проверь слово или загляни в Мастерскую — там много всего.", ink::t2, type::text12, .5f);
        return;
    }
    Keys(c, card);
    const ImGuiID scrolled = c.Id("list");
    const float offset = c.Scroll(scrolled, card, tall, 56);
    const Clip part(c, card);
    const Canvas q = part.At(card.x, card.y - offset).Moving(c.Scrolling(scrolled));
    // the plate follows the pointer when it moves, and the arrow keys
    const ImVec2 moved = ImGui::GetIO().MouseDelta;
    for (int i = 0; i < int(entries.size()); i++) {
        const Box b{pad, entries[size_t(i)].y, card.w - 2 * pad, rowH};
        const bool inside = b.y + b.h > offset && b.y < offset + card.h;
        if (inside && (moved.x != 0 || moved.y != 0) && c.Hot(card) && q.Hot(b)) at = i;
    }
    const float y = glide::mark.To(c, c.Id("plate"), entries[size_t(at)].y);
    q.Fill({pad, y, card.w - 2 * pad, rowH}, ink::w(.075f), 14);
    for (const auto& [name, top] : heads) Line(q, pad + 12, top + 18.5f, name, ink::t2, type::semi12);
    for (int i = 0; i < int(entries.size()); i++) {
        const auto& e = entries[size_t(i)];
        if (e.y + rowH < offset || e.y > offset + card.h) continue;
        const Canvas r = q.In(i).At(pad, e.y);
        Row(r, *e.place, unit(1 - std::abs(y - e.y) / rowH));
        if (c.Hot(card) && r.Click(r.Id("open"), {0, 0, card.w - 2 * pad, rowH})) chosen = e.place, open = false;
    }
}
void QuickSearch::Row(const Canvas& c, const Destination& p, float on) {
    const Box tile{8, 6, 36, 36};
    const float right = field.w - 2 * pad - 14;
    const auto icon = [&](const Shape& shape) { c.Fill(tile, ink::w(.085f), -10), Icon(c, tile.Center().x, tile.Center().y, shape, ink::t1, 18); };
    float end = right - 22 * on;                // where the words at the right end; the arrow of the chosen row pushes them
    const auto note = [&](std::string_view text, ImU32 color) { end -= Line(c, end, 28.2f, text, color, type::semi12, 1) + 12; };
    switch (p.kind) {
    case Destination::Page: icon(*pageIcons[p.index]); break;
    case Destination::Game: c.Picture(Poster(p.index), tile, -10, white, {0, .08f}, {1, .08f + 2 / 3.f}), note(gameShort[p.index], ink::t2); break;
    case Destination::Setting: icon(settingRows[size_t(p.index)].box.x < 600 ? lnc::swatches : lnc::gear), note(settingRows[size_t(p.index)].box.x < 600 ? "Оформление" : "Запуск", ink::t2); break;
    case Destination::Addition: {
        const auto& a = Additions()[size_t(p.index)];
        if (const auto face = a.portrait >= 0 ? Picture(Art::Portrait, a.portrait) : 0; face) c.Picture(face, tile, -10);
        else if (a.theme >= 0) StillSky(c, tile, -10, palettes[a.theme], 1.5f);
        else icon(*kindIcons[a.kind]);
        note(Price(a), a.price ? ink::t1 : ink::t2);
        break;
    }
    default: icon(lnc::chatQuestion);
    }
    Line(c, 56, 21.4f, c.Fit(p.name, end - 56, type::semi14), ink::t1, type::semi14);
    Line(c, 56, 37.9f, c.Fit(p.about, end - 56, type::text12), ink::t2, type::text12);
    if (on > 0) Icon(c, right - 7 + 6 * (1 - on), rowH / 2, lnc::arrowRight, ink::w(.55f * on), 14);
}
void QuickSearch::Keys(const Canvas& c, Box view) {
    if (!c.live) return;
    const int count = int(entries.size()), step = int(ImGui::IsKeyPressed(ImGuiKey_DownArrow)) - int(ImGui::IsKeyPressed(ImGuiKey_UpArrow));
    if (step) {
        at = (at + step + count) % count;
        // the entry stays in sight, the first one of a group with its heading
        const float top = at == 0 ? 0 : entries[size_t(at)].y - headH, bottom = entries[size_t(at)].y + rowH + pad, now = c.Get(c.Id("list"));
        if (top < now) c.ScrollTo(c.Id("list"), top);
        if (bottom > now + view.h) c.ScrollTo(c.Id("list"), bottom - view.h);
    }
    if (ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false)) chosen = entries[size_t(at)].place, open = false;
}
} // namespace fluensia
