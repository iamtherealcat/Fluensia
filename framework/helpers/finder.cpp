#include "../headers/finder.hpp"
#include "../settings/words.hpp"

namespace fluensia {
std::string Lower(std::string_view text) {
    std::string out;
    out.reserve(text.size());
    const char *at = text.data(), *end = at + text.size();
    while (at < end) {
        unsigned c = 0;
        at += ImTextCharFromUtf8(&c, at, end);
        if (c >= 'A' && c <= 'Z') c += 32;
        else if (c >= 0x410 && c <= 0x42F) c += 32;         // А to Я
        else if (c == 0x401 || c == 0x451) c = 0x435;
        char piece[5];
        out += ImTextCharToUtf8(piece, c);
    }
    return out;
}
std::vector<Hit> Search(const std::vector<Shelf>& shelves, std::string_view words) {
    std::vector<Hit> hits;
    std::string want = Lower(words);
    while (!want.empty() && want.back() == ' ') want.pop_back();
    want.erase(0, std::min(want.find_first_not_of(' '), want.size()));
    if (want.empty()) return hits;
    const auto has = [&](std::string_view text) { return Lower(text).find(want) != std::string::npos || Lower(Word(text)).find(want) != std::string::npos; };
    for (const auto& shelf : shelves)
        for (auto& group : *shelf.groups) {
            Hit hit{std::string(Word(shelf.name)) + " \xe2\x80\xba " + std::string(Word(group.title)), shelf.page, shelf.tab, {}};
            const bool all = has(group.title);
            for (auto& row : group.rows) {
                bool inside = all || has(row.label);
                for (const auto& s : row.sub) inside = inside || has(s.label);
                if (inside) hit.rows.push_back(&row);
            }
            if (!hit.rows.empty()) hits.push_back(std::move(hit));
        }
    return hits;
}
} // namespace fluensia
