#pragma once
#include "gpu.hpp"
#include "launcher_controls.hpp"

// "Аккаунт" of the launcher: subscription, plans, key and device.
namespace fluensia {
class AccountPage {
public:
    bool Start(Gpu& gpu, Context& ctx);
    void Draw(const Canvas& c, float age);
    void Dialog(const Canvas& c);               // "Сбросить привязку?" over the blurred window: drawn after everything else of it, below the toast
    bool Asking() const { return asking; }      // the dialog is there: nothing below it takes input
    bool Command(const std::vector<std::string>& words);        // "account ..." of a script
    bool leave = false;                         // "Выйти" was clicked: back to the sign-in; the launcher clears it
private:
    bool asking = false;

    void Subscription(const Canvas& c, float age);
    void Plans(const Canvas& c);
    void Device(const Canvas& c);
};
} // namespace fluensia
