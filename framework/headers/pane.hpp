#pragma once
#include "../settings/look.hpp"
#include "sky.hpp"

// Glass panes. A pane shows the last Sky blurred, darker and more colourful.
namespace fluensia {
void Pane(const Canvas& c, Box b, float r, float veil = 0);          // a card or panel of the launcher; veil: share of black on top (settings page .09)
void FramePane(const Canvas& c, Box b, float r);                     // the window of the launcher itself: glass over the plain gradient
void SidePane(const Canvas& c, Box b, float r);                      // the sidebar of the menu; only its left corners are round
void CardPane(const Canvas& c, Box b, float r);                      // a card of the menu
void Plate(const Canvas& c, Box b, float r, float strength = .5f);   // darker glass on a pane: what lies below its middle, blurred once more
// Tells the plates about glass that was drawn elsewhere: the box of the picture behind it and what it does with the colours
void Lay(const Canvas& c, Box b, const Behind& behind, float light, float colour, float grey);
void Keep(const Canvas& c, float blur = 24);                         // keeps a blurred copy of everything drawn so far, for glass that lies over it
} // namespace fluensia
