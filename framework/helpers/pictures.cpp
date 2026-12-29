#include "../headers/pictures.hpp"
#include "../headers/host.hpp"
#include <algorithm>
#include <map>

namespace fluensia {
namespace {
using Names = std::span<const std::string_view>;
constexpr std::string_view portraits[]{
    "Isadora", "Himito", "Magical Girl", "Kayn", "Techno Cat Girl", "Night Dress", "Purple Music", "Plain Boy",
    "Керамбит «Графит»", "Парные керамбиты", "Балисонг «Дуб и латунь»", "Пистолет «Гравировка»",
    "Нож «Северный ветер»", "Винтовка «Латунь»", "Бабочка «Сумерки»", "Снайперка «Тихий лес»"};

constexpr std::string_view themes[]{"День", "Закат", "Ночь", "Моно"};
constexpr std::string_view maps[]{"Mirage", "Dust II", "Inferno", "Nuke", "Ancient", "Anubis", "Vertigo", "Overpass", "Train", "Office", "Italy"};

constexpr std::string_view agents[]{
    "Mint", "Soldier", "Xbot", "Robot", "Michelle", "Miyu", "FBI", "'Medium Rare' Crasswater", "'The Doctor' Romanov", "Arno The Overgrown", "Blackwolf",
    "Bloody Darryl The Strapped", "Rezan the Redshirt", "Sir Bloody Miami Darryl", "Safecracker Voltzmann", "Little Kev", "Getaway Sally", "Col. Mangos Dabisi"};

constexpr std::string_view faces[]{"Rex"};
constexpr std::string_view skins[]{
    "Driver Gloves | Black Tie", "Driver Gloves | Crimson Weave", "Driver Gloves | Diamondback", "Driver Gloves | Imperial Plaid", "Driver Gloves | King Snake",
    "Driver Gloves | Lunar Weave", "Driver Gloves | Racing Green", "Driver Gloves | Snow Leopard", "Sport Gloves | Amphibious", "Sport Gloves | Omega",
    "Sport Gloves | Pandora's Box", "Sport Gloves | Vice", "Specialist Gloves | Crimson Kimono", "Specialist Gloves | Emerald Web", "Specialist Gloves | Fade",
    "Specialist Gloves | Marble Fade"};
constexpr std::string_view stickers[]{"graffiti", "pyramid", "fish", "mushroom", "paper"};

struct Row { int first; Names names; };                 // resource of the first picture; the others follow
Row Of(Art kind) {
    switch (kind) {
    case Art::Portrait: return {7000, portraits};
    case Art::Ground: return {7020, portraits};
    case Art::Theme: return {7040, themes};
    case Art::Map: return {7060, maps};
    case Art::Agent: return {7080, agents};
    case Art::Avatar: return {7100, faces};
    case Art::Skin: return {7200, skins};
    case Art::Sticker: return {7120, stickers};
    default: return {0, {}};
    }
}

rez::Gpu* gpu = nullptr;
std::map<int, ImTextureID> loaded;
ImTextureID Load(int id) {
    if (const auto it = loaded.find(id); it != loaded.end()) return it->second;
    const auto file = rez::Resource(id);
    return loaded[id] = file.empty() ? ImTextureID(0) : gpu->Load(file);
}
} // namespace

bool LoadPictures(rez::Gpu& g) { gpu = &g; return true; }

ImTextureID Picture(Art kind, int number) {
    const Row row = Of(kind);
    if (!gpu || number < 0 || number >= int(row.names.size())) return 0;
    const int id = row.first + number;
    if (!loaded.contains(id)) return Load(id);
    // one of the neighbours is made ready with each call, so a page does not have to wait for all of its pictures at once
    for (int i = 0; i < int(row.names.size()); i++) if (!loaded.contains(row.first + i)) { Load(row.first + i); break; }
    return loaded[id];
}
int PictureOf(Art kind, std::string_view name) {
    const Names names = Of(kind).names;
    auto it = std::ranges::find(names, name);
    if (it == names.end() && kind == Art::Skin) it = std::ranges::find_if(names, [&](auto n) { return n.starts_with(name) && n.substr(name.size()).starts_with(" | "); });
    return it == names.end() ? -1 : int(it - names.begin());
}
} // namespace fluensia
