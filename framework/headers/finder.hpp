#pragma once
#include "../settings/content.hpp"

// The search of the sidebar: it finds rows of all pages by a part of their name, of the name of their group or of a row behind the gear.
namespace fluensia {
struct Hit {
    std::string title;                  // "Легит, Наведение"
    int page = 0, tab = 0;
    std::vector<Row*> rows;
};
struct Shelf { int page, tab; std::string name; std::vector<Group>* groups; };         // where rows stand
std::vector<Hit> Search(const std::vector<Shelf>& shelves, std::string_view words);
std::string Lower(std::string_view text);           // small letters, "ё" becomes "е"
} // namespace fluensia
