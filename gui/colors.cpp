#include "colors.hpp"
 
unsigned long COL_BG        = 0;
unsigned long COL_PANEL     = 0;
unsigned long COL_ACCENT    = 0;
unsigned long COL_TEXT      = 0;
unsigned long COL_DIM       = 0;
unsigned long COL_GREEN     = 0;
unsigned long COL_RED       = 0;
unsigned long COL_BLUE      = 0;
unsigned long COL_YELLOW    = 0;
unsigned long COL_BORDER    = 0;
unsigned long COL_HIGHLIGHT = 0;
 
unsigned long xcolor(int r, int g, int b) {
    extern Display* dpy;   // defined in main.cpp
    XColor c;
    c.red   = static_cast<unsigned short>(r * 257);
    c.green = static_cast<unsigned short>(g * 257);
    c.blue  = static_cast<unsigned short>(b * 257);
    c.flags = DoRed | DoGreen | DoBlue;
    XAllocColor(dpy, DefaultColormap(dpy, DefaultScreen(dpy)), &c);
    return c.pixel;
}
 
void initColors() {
    COL_BG        = xcolor(15,  15,  20);
    COL_PANEL     = xcolor(22,  27,  38);
    COL_ACCENT    = xcolor(99,  179, 237);  // cyan-blue
    COL_TEXT      = xcolor(210, 220, 230);
    COL_DIM       = xcolor(90,  100, 115);
    COL_GREEN     = xcolor(72,  199, 142);
    COL_RED       = xcolor(240, 80,  80);
    COL_BLUE      = xcolor(60,  130, 255);
    COL_YELLOW    = xcolor(255, 200, 60);
    COL_BORDER    = xcolor(45,  55,  70);
    COL_HIGHLIGHT = xcolor(30,  38,  58);
}
