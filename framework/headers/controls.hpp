#pragma once
#include "../settings/content.hpp"
#include "../settings/look.hpp"
#include "arrival.hpp"
#include "faces.hpp"

// The controls of the menu window. `right` is the right end of the space, `y` the middle, in units; they return their width.
// Colours come from `look` (config/look.hpp): look.tone is the accent, onAccent what stands on it.
namespace fluensia {
enum class Design { Switch, Checkbox, Dot };        // "Тумблер", "Чекбокс", "Точка"
inline Design design = Design::Checkbox;            // chosen on the page Меню, for every switch of the window
inline constexpr float switchW[]{34, 24, 18};    // of the three designs, with the space that belongs to them
void StepDesign(const Canvas& c);               // once per frame: the cross-fade of all switches when another design is chosen

inline constexpr float linkW = 232, selectW = 160;  // width of the lists and of the filled box
inline constexpr float optionPad = 4;               // around the entries of a list
inline constexpr ImU32 popupFill = hex(0x212121), onAccent = hex(0x130F13);     // small windows; words, marks and knobs on the accent
inline constexpr int longTrack = 26, shortTrack = 18;       // columns of squares of a slider: in a card, in a popup

inline ImU32 Ink(float amount) { return hex(0xFFFFFF, amount); }        // white text and lines on every pane
void PaintFill(const Canvas& c, Box b, const Paint& paint, float r);    // a colour or a gradient from left to right

inline bool Held(const Canvas& c, ImGuiID id) { return c.ctx->pressed == id; }      // the mouse button went down on it and is still down
// Buttons, tabs, tiles and entries of the sidebar get a little smaller while they are held; `id` is that of the click
struct Give : Arrival { Give(const Canvas& c, ImGuiID id, Box b, float size = .98f); };

float Switch(const Canvas& c, ImGuiID id, float right, float y, bool& on);
// number and track of small squares. Value, range, step, digits and unit are taken from the row
float Slider(const Canvas& c, ImGuiID id, float right, float y, Row& row, int columns = longTrack);
float SelectBox(const Canvas& c, ImGuiID id, float right, float y, Row& row, float w = selectW);
float LinkValue(const Canvas& c, ImGuiID id, float right, float y, Row& row, bool lit);      // lit: the pointer is on its row
void OpenLink(const Canvas& c, ImGuiID id, float right, float y, Row& row);                   // the list or window behind the value
// total: width of the whole bar, 0: as wide as the words need it
float SegmentBar(const Canvas& c, ImGuiID id, float right, float y, const std::vector<std::string>& words, int& choice, float total = 0);
float SegmentBar(const Canvas& c, ImGuiID id, float right, float y, const std::vector<const Shape*>& icons, int& choice);

enum class Tint { Accent, Plate, Quiet };
bool PushButton(const Canvas& c, ImGuiID id, Box b, std::string_view text, Tint tint = Tint::Plate, const Shape* icon = nullptr);
// a picture that lights up under the pointer and gets a plate; ink: its opacity at rest, plate: opacity of the plate at rest
bool IconButton(const Canvas& c, ImGuiID id, float x, float y, const Shape& icon, float ink = .6f, float size = 20, float box = 24, float plate = 0);
bool SwatchBox(const Canvas& c, ImGuiID id, float x, float y, const Paint& paint, float shown = 1);

void CardBox(const Canvas& c, Box b);                               // the glass card of a group
void GroupTitle(const Canvas& c, float x, float y, std::string_view text);
void Divider(const Canvas& c, float x, float y, float w);
void Tooltip(const Canvas& c, ImGuiID id, Box row, std::string_view text, bool over);       // above the row, after a moment
std::string ValueText(const Row& row);

// --- small windows
inline Box room;                                                    // pixels of the menu window: they open upwards when they would leave it
void PopupBox(const Canvas& c, float w, float h);                   // background and shadow
// Opens a window of w x h below the control `b`, right edges together, or above it. It draws its background itself
Popup& OpenUnder(const Canvas& c, ImGuiID id, Box b, float w, float h, std::function<void(Canvas&, Popup&)> draw, const Way& in);
Popup& OpenUnder(const Canvas& c, ImGuiID id, Box b, float w, float h, std::function<void(Canvas&, Popup&)> draw);
// a list with the check mark before the chosen entry; filled: behind it, and the entry stands on a plate
void OpenList(const Canvas& c, ImGuiID id, Box b, float w, const std::vector<std::string>& options, std::function<bool(int)> chosen, std::function<void(int)> pick, bool filled, bool stays = false);
void OpenBind(const Canvas& c, ImGuiID id, Box b, Bind& bind);      // key and mode of a function
} // namespace fluensia
