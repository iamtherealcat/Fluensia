#pragma once
#include "launcher_controls.hpp"

// "Нужна помощь?": two cards in the middle of the window, which is out of focus behind them.
namespace fluensia {
class Help {
public:
    void Draw(const Canvas& c);
    bool open = false;
};
} // namespace fluensia
