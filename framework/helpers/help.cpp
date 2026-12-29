#include "../headers/help.hpp"
#include "../headers/sheet.hpp"

namespace fluensia {
void Help::Draw(const Canvas& stage) {
    const Canvas c = stage.In("help");
    Sheet(c, open, [&](const Canvas& q) {
        const Box above{260, 203, 480, 216}, below{260, 423, 480, 73};
        SheetCard(q, above), SheetCard(q, below);       // the shadow of the lower one lies on the upper one
        if (Round(q, c.Id("close"), 714, 229, 28, lnc::close, 13)) open = false;
        Icon(q, 499.73f, 241.02f, lnc::logoMark, ink::t1, 36);
        Line(q, 500, 296.87f, "Нужна помощь?", ink::t1, type::bold17, .5f);
        Line(q, 500, 331.9f, "Опиши, что случилось, и мы поможем разобраться.", ink::t2, type::text13, .5f);
        const auto answer = [&](const char* text, const Shape& icon) { open = false, ShowToast(*c.ctx, text, &icon); };
        if (Capsule(q, c.Id("write"), {280, 356, 440, 40}, "Написать в поддержку")) answer("Поддержка скоро появится", lnc::clock);
        Line(q, 279.94f, 454.82f, "Мы на связи.", ink::t1, type::semi14);
        Line(q, 279.87f, 476.86f, "Пиши в Discord или Telegram.", ink::t2, type::text13);
        if (Capsule(q, c.Id("discord"), {531, 444.5f, 82.4f, 32}, "Discord", nullptr, Tone::Neutral)) answer("Discord скоро появится", lnc::community);
        if (Capsule(q, c.Id("telegram"), {626, 444.5f, 93.3f, 32}, "Telegram", nullptr, Tone::Neutral)) answer("Telegram скоро появится", lnc::clock);
        // a click beside the cards closes it as well
        if (q.Press({0, 0, 1000, 700}) && !above.Has(q.Mouse()) && !below.Has(q.Mouse())) open = false;
        if (q.live && ImGui::IsKeyPressed(ImGuiKey_Escape, false)) open = false, c.ctx->taken = true;
    });
}
} // namespace fluensia
