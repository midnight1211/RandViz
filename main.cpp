// ============================================================
// Randomized Algorithms & Probabilistic Data Structures
// Visualizer — Raw Xlib GUI, C++23, STL only
// ============================================================
// Build:  make
// Manual: see Makefile for the full g++ invocation
// ============================================================

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>

#include <iostream>

#include "rng.hpp"
#include "demo/demos.hpp"
#include "gui/colors.hpp"
#include "gui/draw.hpp"

// Global Xlib handles — referenced by gui/colors.cpp and gui/draw.cpp
Display* dpy = nullptr;
Window   win = 0;
GC       gc  = 0;

int main() {
    dpy = XOpenDisplay(nullptr);
    if (!dpy) {
        std::cerr << "Cannot open X display.\n";
        return 1;
    }

    int scr = DefaultScreen(dpy);

    win = XCreateSimpleWindow(
        dpy, RootWindow(dpy, scr),
        100, 50, static_cast<unsigned>(scrW), static_cast<unsigned>(scrH),
        1, BlackPixel(dpy, scr), BlackPixel(dpy, scr));

    XStoreName(dpy, win,
               "Randomized Algorithms & Probabilistic DS Visualizer");
    XSelectInput(dpy, win,
                 ExposureMask | KeyPressMask |
                 ButtonPressMask | StructureNotifyMask);
    XMapWindow(dpy, win);

    gc = XCreateGC(dpy, win, 0, nullptr);
    initColors();

    // Prefer a fixed-width font for legibility
    XFontStruct* font =
        XLoadQueryFont(dpy, "-*-fixed-medium-r-normal-*-13-*-*-*-*-*-*-*");
    if (!font) font = XLoadQueryFont(dpy, "fixed");
    if (font)  XSetFont(dpy, gc, font->fid);

    buildDemos();

    XEvent ev;
    bool running = true;
    bool dirty   = true;

    while (running) {
        // Block until an event arrives, then drain the queue
        while (XPending(dpy) || !dirty) {
            XNextEvent(dpy, &ev);

            switch (ev.type) {
            case Expose:
                if (ev.xexpose.count == 0) dirty = true;
                break;

            case ConfigureNotify:
                scrW = ev.xconfigure.width;
                scrH = ev.xconfigure.height;
                dirty = true;
                break;

            case KeyPress: {
                KeySym ks = XLookupKeysym(&ev.xkey, 0);
                if (ks == XK_q || ks == XK_Q || ks == XK_Escape) {
                    running = false;
                } else if (ks == XK_Down || ks == XK_j) {
                    gSelected = (gSelected + 1) % (int)gDemos.size();
                    dirty = true;
                } else if (ks == XK_Up || ks == XK_k) {
                    gSelected = (gSelected - 1 + (int)gDemos.size()) % (int)gDemos.size();
                    dirty = true;
                } else if (ks == XK_r || ks == XK_R) {
                    gRng.seed(std::random_device{}());
                    buildDemos();
                    dirty = true;
                }
                break;
            }

            case ButtonPress:
                if (ev.xbutton.x < SIDE_W) {
                    int idx = sidebarHitIndex(ev.xbutton.y);
                    if (idx >= 0) { gSelected = idx; dirty = true; }
                }
                break;
            }

            if (!XPending(dpy)) break;
        }

        if (dirty) {
            drawSidebar();
            drawContent();
            XFlush(dpy);
            dirty = false;
        }
    }

    XDestroyWindow(dpy, win);
    XCloseDisplay(dpy);
    return 0;
}
