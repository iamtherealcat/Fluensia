#include "headers/host.hpp"
#include "headers/launcher.hpp"
#include "headers/menu.hpp"
#include "headers/pictures.hpp"
#include "headers/posters.hpp"
#include "headers/settings.hpp"
#include "headers/skins.hpp"
#include "headers/sky.hpp"
#include "headers/faces.hpp"
#include "headers/launcher_controls.hpp"
#include "headers/workshop_parts.hpp"
#include <windows.h>

namespace fluensia {
struct Program final : App {
    Launcher launcher;
    Menu menu;
    bool waiting = true;                // the menu has not come in since the launcher disappeared
    static constexpr double pause = 17 / 60.;       // between the two windows
    ImVec2 screen{};                    // in units
    const wchar_t* Title() const override { return L"Fluensia"; }
    float TextScale() const override { return launcher.open ? launcherScale : menu.Pixels(); }
    void Fonts(FontSet& f) override {
        f.gamma = .62f, f.cyrillic = true;
        MenuFonts(f);
        LauncherFonts(f);
        WorkshopFonts(f);
        SkinFonts(f);
    }
    bool Start(Gpu& gpu, Context& ctx) override {
        return StartSky(gpu) && LoadPosters(gpu) && LoadPictures(gpu) && launcher.Start(gpu, ctx) && menu.Start(gpu, ctx);
    }
    void Command(const std::vector<std::string>& words) override {
        if (words.empty() || SkyCommand(words) || menu.Command(words)) return;
        if (words[0] == "menu") launcher.open = false, launcher.left = 9;       // straight to the second window
        else launcher.Command(words);
    }
    void Frame(Canvas& stage) override {
        screen = {stage.ctx->size.x / stage.z, stage.ctx->size.y / stage.z};
        StepSky(stage);
        Outside(stage);
        if (!played) menu.Place(screen);
        launcher.Draw(stage);
        if (launcher.open) waiting = true;
        else if (launcher.left >= pause) {
            if (waiting) waiting = false, menu.Show();
            menu.Draw(stage);
        }
        if (std::exchange(launcher.minimize, false) && !played)
            if (void* handle = ImGui::GetMainViewport()->PlatformHandleRaw) ShowWindow(static_cast<HWND>(handle), SW_MINIMIZE);
        close = launcher.close || menu.close;
    }
    void Solid(std::vector<Box>& parts) override {
        if (OutsideShown()) parts.push_back({0, 0, screen.x, screen.y});       // the sky fills it
        else parts.push_back(launcher.open ? launcher.window : menu.window);
    }
};
} // namespace fluensia

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    fluensia::Program program;
    return rez::Main(instance, program);
}
