#pragma once
#include "gpu.hpp"
#include "launcher_controls.hpp"

// "Настройки" of the launcher: look of both windows (config/look.hpp), start and updates of the program.
namespace fluensia {
inline constexpr std::string_view startModes[]{"Internal", "External"}, channels[]{"Stable", "Beta"};
// what else is chosen here; other pages show it
struct Preferences {
    int mode = 0, channel = 0;                  // of startModes and channels
    bool closes = false, tells = true;          // "Закрывать после запуска", "Сообщать об обновлениях"
};
inline Preferences preferences;
bool OutsideShown();                            // "Песочница": the sky's gradient fills the screen behind the windows

class SettingsPage {
public:
    bool Start(Gpu& gpu, Context& ctx);
    void Draw(const Canvas& c, float age);
    bool Command(const std::vector<std::string>& words);        // "settings ..." of a script
    int go = -1;                                // a page of the sidebar to open ("Что нового": 2); the launcher sets it back to -1
private:
    float jump = -1;                            // a script scrolls to this place

    void Appearance(const Canvas& c);
    void Themes(const Canvas& c);
    void Theme(const Canvas& c, ImGuiID id, int theme);
    void Accents(const Canvas& c);
    void Sliders(const Canvas& c);
    void Launching(const Canvas& c);
    void About(const Canvas& c);
};
} // namespace fluensia
