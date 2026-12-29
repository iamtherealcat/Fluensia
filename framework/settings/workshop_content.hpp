#pragma once
#include "look.hpp"
#include <span>

// Sample data of the launcher pages Мастерская, Обновления and Аккаунт. Everything here is made up and stays inside the program.
namespace fluensia {
enum Game { gCounter, gValorant, gDota, gDuty, gameCount };
inline constexpr const char* gameShort[gameCount]{"CS2", "VAL", "Dota", "CoD"};
inline constexpr const char* gameLong[gameCount]{"Counter-Strike 2", "Valorant", "Dota 2", "Call of Duty"};

enum Kind { kAgent, kWeapon, kSkybox, kMap, kConfig, kLua, kScript, kTheme, kSound, kindCount };
struct KindInfo {
    const char* one;                    // on a card
    const char* many;                   // in the filter
    const char* inside[3];              // what such an addition brings
};
extern const KindInfo kinds[kindCount];

struct Addition {
    const char* name;
    const char* author;
    Kind kind;
    Game game;
    const char* loads;                  // how often it was loaded
    int price;                          // roubles, 0: free
    const char* version;
    const char* about;
    bool owned = false;                 // installed from the beginning
    bool old = false;                   // made for an older menu
    int portrait = -1;                  // Art::Portrait
    int theme = -1;                     // its picture is the sky of this theme
    int wide = -1;                      // Featured: only for the large picture of its details
};
std::span<const Addition> Additions();
inline constexpr int slides[]{0, 5, 8, 16, 17, 19, 20};      // the featured ones
std::string Price(const Addition& a);                       // "149 ₽" or "Бесплатно"
std::string Counted(int n, const char* one, const char* few, const char* many);       // "3 дополнения"

enum Change { cNew, cBetter, cFixed, changeCount };
inline constexpr const char* changeNames[changeCount]{"Новое", "Улучшено", "Исправлено"};
struct Note {
    const char* text;
    Change kind;
};
struct Release {
    const char* version;
    const char* title;
    const char* when;
    const char* about;
    std::vector<Note> notes;
    int Count(Change kind) const;
};
const std::vector<Release>& Releases();

inline constexpr const char* userName = "Rex";
struct Plan {
    const char* name;
    const char* price;
    const char* term;
    const char* lines[3];
};
inline constexpr Plan plans[]{
    {"Неделя", "199 ₽", "/ 7 дней", {"Internal и External", "Все функции меню", "Обновления"}},
    {"Месяц", "499 ₽", "/ 30 дней", {"Всё из «Недели»", "Сброс HWID раз в месяц", "Поддержка без очереди"}},
    {"Навсегда", "1990 ₽", "/ без срока", {"Всё из «Месяца»", "Доступ к Beta-ветке", "Платишь один раз"}},
};
inline constexpr int ownPlan = 1;
} // namespace fluensia
