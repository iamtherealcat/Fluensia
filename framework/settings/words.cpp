#include "words.hpp"
#include <unordered_map>

namespace fluensia {
namespace {
std::unordered_map<std::string_view, std::string_view>& Table() {
    static std::unordered_map<std::string_view, std::string_view> table;
    return table;
}
} // namespace
void AddWords(const std::vector<Pair>& pairs) { for (const auto& p : pairs) Table().try_emplace(p.russian, p.english); }
std::string_view Word(std::string_view russian) {
    if (language == lRussian) return russian;
    const auto at = Table().find(russian);
    return at == Table().end() ? russian : at->second;
}
} // namespace fluensia
