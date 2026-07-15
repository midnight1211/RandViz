#pragma once
// ========================================================
// Color palette for the dark Xlib UI.
// All colors are allocated once in initColors() and stored as
// X11 pixel values (unsigned long).
// ========================================================
#include <X11/Xlib.h>

// Palette - defined in colors.hpp
extern unsigned long COL_BG;
extern unsigned long COL_PANEL;
extern unsigned long COL_ACCENT;
extern unsigned long COL_TEXT;
extern unsigned long COL_DIM;
extern unsigned long COL_GREEN;
extern unsigned long COL_RED;
extern unsigned long COL_BLUE;
extern unsigned long COL_YELLOW;
extern unsigned long COL_BORDER;
extern unsigned long COL_HIGHLIGHT;

// Allocate as RGB color from the default colormap.
unsigned long xcolor(int r, int g, int b);

// Allocate all palette entries above. Call once after opening the display.
void initColors();
