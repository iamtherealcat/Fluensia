#pragma once
#include "../settings/look.hpp"
#include "../settings/skins.hpp"
#include "../settings/skins_layout.hpp"
#include "host.hpp"

// Text roles and single controls of the page Скины. Boxes and places are units of the menu window.
namespace fluensia {
enum SkinFace {
    sBadge = 100,       // the weapon on a card
    sName,              // the skin on a card, made smaller when it is long
    sHead,              // title of the preview: the weapon
    sSkin,              // and its skin
    sSub,               // the line below it
    sPill,              // "Надеть скин" on a card
    sWear,              // FN to BS
    sTab,               // Наклейки, Брелок
    sButton,            // Надеть
    skinFacesEnd
};
void SkinFonts(FontSet& f);             // called in App::Fonts

struct CardFace {
    Rarity rarity = rStock;
    std::string_view badge, name;
    ImTextureID picture = 0;            // premultiplied, fills the upper part of the card
    float loaded = 1;                   // 0: the pale silhouette, 1: the picture
    const Shape* silhouette = nullptr;
    bool stock = false;                 // nothing is put on: a dark card with a plus
    bool worn = false, chosen = false;  // has no button; is a little larger
    bool wears = true;                  // has the button at all (not on the overview and the models)
    bool opens = false;                 // leads to another page: the pointer lights the card up
    bool person = false;                // he makes room for the name above the button
    float back = 0;                     // the name begins so much further to the left
};
enum class CardHit { None, Open, Wear };
CardHit SkinCard(const Canvas& c, ImGuiID id, float x, float y, const CardFace& f);
inline constexpr Box cardPicture{4, 22, 105.33f, 79};   // where the picture lies on the card

// A part that comes in: it fades in, rises and grows. seconds: since it began, below 0 it is not there yet; soft: it gets sharp as well,
// as everything does when the whole page is opened, then page is the opacity of the page it stands on
struct Coming { float seconds; bool soft = false; float page = 1; };
struct Arrive : Canvas {
    Arrive(const Canvas& c, Box b, const Coming& in);
    ~Arrive();
    Arrive(const Arrive&) = delete;
    Arrive& operator=(const Arrive&) = delete;
    bool Hidden() const { return shown <= 0; }

private:
    Box box;
    float shown;
    bool open, blurred;
};
// one of the places below "Наклейки": a plus, or the picture that was chosen; returns true when it is clicked
bool Slot(const Canvas& c, ImGuiID id, Box b, ImTextureID picture, float size);
// the scale of the wear; returns true while it is dragged
bool WearBar(const Canvas& c, ImGuiID id, Box b, float& wear);
void RarityLine(const Canvas& c, Box card, float r, ImU32 color);      // the lower edge of a card
bool SkinCards(Gpu& gpu);               // makes the shader and the watermark of the cards
} // namespace fluensia
