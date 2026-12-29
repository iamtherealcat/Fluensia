#pragma once
#include <string_view>
#include <vector>

// The language of the interface: every text is written in Russian in the sources, Word() gives it in the chosen language.
namespace fluensia {
enum Language { lRussian, lEnglish, languages };
inline int language = lRussian;

struct Pair { std::string_view russian, english; };
void AddWords(const std::vector<Pair>& pairs);          // a part brings its own words in Start; both texts must last
void MenuWords();                                       // those of the pages of the menu, before the words of its parts
std::string_view Word(std::string_view russian);        // the text itself when there is no translation
} // namespace fluensia
