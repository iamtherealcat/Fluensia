#pragma once
#include "words.hpp"

// The form of a Russian noun after a number: 1 карта, 3 карты, 5 карт.
namespace fluensia {
inline std::string_view Plural(int n, std::string_view one, std::string_view few, std::string_view many) {
    const int last = n % 10, tens = n % 100 / 10;
    return Word(tens == 1 || last == 0 || last > 4 ? many : last == 1 ? one : few);
}
} // namespace fluensia
