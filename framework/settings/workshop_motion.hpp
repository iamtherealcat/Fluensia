#pragma once
#include "look.hpp"
#include "../headers/canvas.hpp"

// How the pages Мастерская, Обновления, Аккаунт and Настройки of the launcher move, as fitted to the recording.
namespace fluensia::glide {
using namespace rez;

// a spring by its response in seconds and its damping ratio
struct Swing {
    float response, ratio;
    float Rate() const { return 2 * pi / response; }
    float To(const Canvas& c, ImGuiID id, float goal) const {
        if (!look.motion) c.ctx->springs[id] = {goal, 0, goal};
        return c.Bounce(id, goal, Rate() * Rate(), 2 * ratio * Rate());
    }
    // the way from 0 to 1 after t seconds
    float At(float t) const {
        if (t <= 0) return 0;
        const float w = Rate(), wd = w * std::sqrt(1 - ratio * ratio);
        return 1 - std::exp(-ratio * w * t) * (std::cos(wd * t) + ratio * w / wd * std::sin(wd * t));
    }
};
inline void Rest(const Canvas& c, ImGuiID id, float at) { c.ctx->springs[id] = {at, 0, at}; }       // puts a spring there
// starts the way from 0 to 1 anew, as if it had begun `ahead` seconds ago
inline void Restart(const Canvas& c, ImGuiID id, const Swing& way, float ahead) {
    constexpr float dt = 1e-3f;
    c.ctx->springs[id] = {way.At(ahead), (way.At(ahead + dt) - way.At(ahead)) / dt, 1};
}
// a transition, or none while "Анимации интерфейса" is off
inline float Go(const Canvas& c, ImGuiID id, float goal, const Way& way) { return c.Go(id, goal, look.motion ? way : Way{0, way.curve}); }

// A page that opens: its three blocks rise and become visible one after the other. way: points below its place where a block starts;
// late: seconds until it begins to show
struct Rise { Swing spring; float way, late; };
constexpr Rise rise[]{{{.445f, .558f}, 11.2f, .052f}, {{.31f, .703f}, 8.8f, 0}, {{.303f, .87f}, 9.5f, 0}};
constexpr Way appear{.279f, ease::cssOut};
// seconds between the opening of the page and the start of each block
constexpr float workshopAfter[]{.008f, .07f, .11f}, updatesAfter[]{0, .058f, .095f}, accountAfter[]{.017f, .114f, .165f}, settingsAfter[]{.004f, .094f, .122f};

constexpr Swing slides{.55f, .865f};            // the featured carousel, one step
constexpr float slideRest = 5.17f;              // seconds until it goes on by itself
constexpr Swing regroup{.38f, .9f};             // cards of the workshop: the way to their new place, and what a filter hides and shows
constexpr Swing restack{.396f, .86f};           // rows of the history
constexpr Swing fade{.3f, .86f};                // the counter above the cards and the room that its words need
constexpr float rollWay = .37f, rollSize = .5f, rollBlur = .09f;        // a rolling text: how far (em), small and blurred (em) its characters go
// seconds from one character that changes to the next, from the old one to the one that replaces it, and how long it has been on its way when it starts to show
struct Rolling { float step, late, lead; };
constexpr Rolling rollWords{.0185f, 0, .017f}, rollNumber{.074f, .03f, .066f};      // the counter; the number of a version
constexpr float hidden = 487;                   // a card that was out of sight comes from there
constexpr float gone = .5f;                     // seconds: what comes back earlier than that is still on its way out and turns round
constexpr Swing mark{.32f, .85f};               // the plate under the chosen kind
constexpr Way strip{.108f, ease::inOut};        // the row of kinds brings the chosen one to its middle
constexpr Way tint{.13f, ease::cssOut};         // colours of words, icons and rows when they are chosen
constexpr Way hover{.12f, ease::cssOut};
constexpr float give = .018f;                   // a row or a tile that is held down is so much smaller
constexpr Way press{.05f, ease::cssOut}, release{.13f, ease::cssOut};
constexpr Way knob{.15f, ease::cssOut};         // of a slider
constexpr float dead = .42f;                    // opacity of a row that has no effect at the moment
constexpr Way deaden{.19f, ease::cssOut};

constexpr Swing panelIn{.389f, .902f}, panelOut{.406f, .9f};            // details of an addition
constexpr float panelWay = 46.7f;
constexpr Way panelShow{.265f, ease::cssOut}, panelHide{.23f, ease::cssOut};
constexpr float installStep = .065f, installSteps = 24;      // the bar of the installation jumps: seconds between two steps
constexpr Way installed{.25f, ease::cssOut};

// the bar of the days on the page Аккаунт: seconds to the top (share of the whole bar), then it turns
constexpr float barUp = .45f, barTop = .931f, barTurns = .52f, barBack = .795f;
constexpr Bezier barTurn{.81f, .62f, .559f, .98f};

constexpr Way dialogShow{.228f, ease::cssOut}, dialogHide{.203f, ease::cssOut}, dialogBlur{.195f, ease::cssOut};
} // namespace fluensia::glide
