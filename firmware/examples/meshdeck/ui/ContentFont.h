#pragma once
#include <Adafruit_GFX.h>
// Derived from Adafruit GFX classic bitmap font (BSD licence, see THIRD_PARTY.md).
// Ten-pixel cell versus the normal eight: +2 px, preserving familiar glyphs
// and six-pixel advance so names, values and buttons retain their alignment.
extern const GFXfont MeshQuokkaLargeFont;
inline void setContentFont(GFXcanvas16& c, bool large) {
  int16_t x=c.getCursorX(), y=c.getCursorY();
  c.setFont(large ? &MeshQuokkaLargeFont : nullptr);
  c.setCursor(x,y); // GFX changes the baseline when switching fonts.
}
