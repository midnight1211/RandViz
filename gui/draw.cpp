#include "draw.hpp"
#include "colors.hpp"
#include "../demo/demos.hpp"

#include <X11/Xlib.h>
#include <X11/Xutil.h>

#include <algorithm>
#include <cmath>
#include <sstream>
#include <string>

// Globals defined in main.cpp
extern Display* dpy;
extern Window   win;
extern GC       gc;
int scrW = 1280;
int scrH = 780;

// ─────────────────────────────────────────────────────────────
//  Primitive helpers
// ─────────────────────────────────────────────────────────────
void drawText(int x, int y, const std::string& s, unsigned long col, bool center) {
    XSetForeground(dpy, gc, col);
    if (center) {
        XFontStruct* fs = XQueryFont(dpy, XGContextFromGC(gc));
        if (fs) {
            int w2 = XTextWidth(fs, s.c_str(), (int)s.size());
            x -= w2 / 2;
        }
    }
    XDrawString(dpy, win, gc, x, y, s.c_str(), (int)s.size());
}

void fillRect(int x, int y, int w, int h, unsigned long col) {
    XSetForeground(dpy, gc, col);
    XFillRectangle(dpy, win, gc, x, y,
                   static_cast<unsigned>(w), static_cast<unsigned>(h));
}

void drawRect(int x, int y, int w, int h, unsigned long col) {
    XSetForeground(dpy, gc, col);
    XDrawRectangle(dpy, win, gc, x, y,
                   static_cast<unsigned>(w), static_cast<unsigned>(h));
}

void drawLine(int x1, int y1, int x2, int y2, unsigned long col) {
    XSetForeground(dpy, gc, col);
    XDrawLine(dpy, win, gc, x1, y1, x2, y2);
}

// ─────────────────────────────────────────────────────────────
//  Bar chart
// ─────────────────────────────────────────────────────────────
void drawBars(const std::vector<std::pair<std::string,double>>& bars,
              int ox, int oy, int w, int h) {
    if (bars.empty()) return;

    double maxV = 0;
    for (auto& [l, v] : bars) maxV = std::max(maxV, v);
    if (maxV == 0) maxV = 1;

    int n  = (int)bars.size();
    int bw = std::max(4, (w - 20) / n - 4);
    int bx = ox + 10;

    for (int i = 0; i < n; ++i) {
        int bh = (int)((double)(h - 30) * bars[i].second / maxV);
        unsigned long col =
            (bars[i].second > maxV * 0.8) ? COL_ACCENT :
            (bars[i].second > maxV * 0.4) ? COL_BLUE   : COL_DIM;

        fillRect(bx, oy + h - 20 - bh, bw, bh, col);

        // Short label below axis
        std::string lbl = bars[i].first;
        if (lbl.size() > 5) lbl = lbl.substr(0, 4);
        drawText(bx, oy + h - 6, lbl, COL_DIM);

        // Value above bar
        if (bh > 14) {
            std::ostringstream ss;
            ss << (int)bars[i].second;
            drawText(bx, oy + h - 22 - bh, ss.str(), COL_TEXT);
        }
        bx += bw + 4;
    }
    drawLine(ox + 10, oy + h - 20, ox + w, oy + h - 20, COL_BORDER);
}

// ─────────────────────────────────────────────────────────────
//  Scatter plot (Monte Carlo Pi)
// ─────────────────────────────────────────────────────────────
void drawScatter(const std::vector<std::pair<double,double>>& pts,
                 const std::vector<bool>& inCircle,
                 int ox, int oy, int sz) {
    drawRect(ox, oy, sz, sz, COL_BORDER);

    // Unit circle outline
    XSetForeground(dpy, gc, COL_DIM);
    XDrawArc(dpy, win, gc, ox, oy,
             static_cast<unsigned>(sz), static_cast<unsigned>(sz),
             0, 360 * 64);

    // Draw up to 1500 points for speed
    int n = std::min((int)pts.size(), 1500);
    for (int i = 0; i < n; ++i) {
        double px = (pts[i].first  + 1) / 2.0 * sz + ox;
        double py = (1 - (pts[i].second + 1) / 2.0) * sz + oy;
        XSetForeground(dpy, gc, inCircle[i] ? COL_GREEN : COL_RED);
        XFillRectangle(dpy, win, gc, (int)px, (int)py, 2, 2);
    }
}

// ─────────────────────────────────────────────────────────────
//  Random walk
// ─────────────────────────────────────────────────────────────
void drawWalk(const std::vector<std::pair<int,int>>& walk,
              int ox, int oy, int w, int h) {
    if (walk.size() < 2) return;

    int mnx = walk[0].first,  mxx = mnx;
    int mny = walk[0].second, mxy = mny;
    for (auto& [x, y] : walk) {
        mnx = std::min(mnx, x); mxx = std::max(mxx, x);
        mny = std::min(mny, y); mxy = std::max(mxy, y);
    }
    int rw = std::max(1, mxx - mnx);
    int rh = std::max(1, mxy - mny);

    auto tx = [&](int x) { return ox + (int)((x - mnx) * 1.0 / rw * (w - 20)) + 10; };
    auto ty = [&](int y) { return oy + h - (int)((y - mny) * 1.0 / rh * (h - 20)) - 10; };

    int n = (int)walk.size();
    for (int i = 1; i < n; ++i) {
        int r = 60  + (int)(179.0 * i / n);
        int g = 80  + (int)(100.0 * (n - i) / n);
        int b = 220;
        unsigned long col = xcolor(std::min(r, 255), std::min(g, 255), b);
        XSetForeground(dpy, gc, col);
        XDrawLine(dpy, win, gc,
                  tx(walk[i-1].first), ty(walk[i-1].second),
                  tx(walk[i].first),   ty(walk[i].second));
    }

    // Start = green dot, end = red dot
    XSetForeground(dpy, gc, COL_GREEN);
    XFillArc(dpy, win, gc,
             tx(walk[0].first) - 4, ty(walk[0].second) - 4, 8, 8, 0, 360*64);
    XSetForeground(dpy, gc, COL_RED);
    XFillArc(dpy, win, gc,
             tx(walk.back().first) - 4, ty(walk.back().second) - 4, 8, 8, 0, 360*64);
}

// ─────────────────────────────────────────────────────────────
//  Skip list lanes
// ─────────────────────────────────────────────────────────────
void drawSkipList(const std::vector<std::pair<int,int>>& lanes,
                  int ox, int oy, int w, int h) {
    if (lanes.empty()) return;

    int n = (int)lanes.size();
    int cellW = std::min(60, (w - 20) / n);

    int maxLvl = 0;
    for (auto& [k, l] : lanes) maxLvl = std::max(maxLvl, l);
    maxLvl = std::max(maxLvl, 1);

    int cellH = std::min(30, (h - 20) / (maxLvl + 2));

    // Horizontal lane lines
    for (int lv = 0; lv <= maxLvl; ++lv) {
        int y = oy + h - 20 - lv * cellH;
        drawLine(ox + 10, y, ox + 10 + n * cellW, y, COL_BORDER);
        drawText(ox, y - cellH / 2, "L" + std::to_string(lv), COL_DIM);
    }

    // Nodes
    for (int i = 0; i < n; ++i) {
        auto [key, lvl] = lanes[i];
        int x = ox + 10 + i * cellW;
        for (int l = 0; l <= lvl; ++l) {
            int y = oy + h - 20 - l * cellH;
            fillRect(x + 2, y - cellH + 2, cellW - 4, cellH - 2, COL_HIGHLIGHT);
            drawRect(x + 2, y - cellH + 2, cellW - 4, cellH - 2, COL_ACCENT);
            if (l == 0)
                drawText(x + 4, y - cellH / 2 + 5, std::to_string(key), COL_TEXT);
        }
    }
}

// ─────────────────────────────────────────────────────────────
//  Bit array (Bloom filter visualisation)
// ─────────────────────────────────────────────────────────────
void drawBits(const std::vector<bool>& bits, int ox, int oy, int w, int h) {
    int n    = (int)bits.size();
    int cols = std::min(64, n);
    int rows = (n + cols - 1) / cols;
    int cw   = std::max(3, (w - 10) / cols);
    int ch   = std::max(3, (h - 10) / rows);

    for (int i = 0; i < n; ++i) {
        int r = i / cols, c = i % cols;
        unsigned long col = bits[i] ? COL_ACCENT : COL_BORDER;
        fillRect(ox + c * cw, oy + r * ch, cw - 1, ch - 1, col);
    }
}

// ─────────────────────────────────────────────────────────────
//  Heat-map grid (Count-Min Sketch table)
// ─────────────────────────────────────────────────────────────
void drawGrid(const std::vector<std::vector<int>>& grid,
              const std::string& label,
              int ox, int oy, int w, int h) {
    if (grid.empty()) return;

    int rows = (int)grid.size();
    int cols = std::min((int)grid[0].size(), 12);
    int cw   = std::min(40, (w - 60) / cols);
    int ch   = std::min(28, (h - 30) / rows);

    drawText(ox, oy + 14, label, COL_DIM);

    int mx = 1;
    for (auto& row : grid)
        for (int v : row) mx = std::max(mx, v);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int v = grid[r][c];
            int intensity = (v == 0) ? 0 : std::max(40, (int)(200.0 * v / mx));
            unsigned long col = xcolor(0, intensity / 3, intensity);
            fillRect(ox + 60 + c * cw, oy + 22 + r * ch, cw - 1, ch - 1, col);
            if (cw > 20 && v > 0)
                drawText(ox + 62 + c * cw, oy + 22 + r * ch + ch - 4,
                         std::to_string(v), COL_TEXT);
        }
        drawText(ox + 2, oy + 22 + r * ch + ch - 4,
                 "row " + std::to_string(r), COL_DIM);
    }
}

// ─────────────────────────────────────────────────────────────
//  Sidebar
// ─────────────────────────────────────────────────────────────
void drawSidebar() {
    fillRect(0, 0, SIDE_W, scrH, COL_PANEL);
    drawLine(SIDE_W, 0, SIDE_W, scrH, COL_BORDER);

    // Header
    fillRect(0, 0, SIDE_W, HEADER_H, xcolor(18, 22, 32));
    drawText(12, 20, "RANDOM ALGORITHMS", COL_ACCENT);
    drawText(12, 38, "& PROBABILISTIC DS",  COL_DIM);

    // Demo list
    int y = HEADER_H + 8;
    for (int i = 0; i < (int)gDemos.size(); ++i) {
        bool sel = (i == gSelected);
        if (sel) fillRect(0, y - 2, SIDE_W, 20, COL_HIGHLIGHT);

        unsigned long col = sel ? COL_ACCENT : (i < 13 ? COL_TEXT : COL_GREEN);
        std::string t = gDemos[i].title;
        if (t.size() > 30) t = t.substr(0, 28) + "..";
        drawText(10, y + 13, t, col);

        if (sel) drawLine(0, y - 2, 3, y + 18, COL_ACCENT);
        y += 22;
    }

    // Legend
    int ly = scrH - 80;
    drawLine(0, ly, SIDE_W, ly, COL_BORDER);
    drawText(10, ly + 18, "\xe2\x96\xa0 Randomized Algorithms", COL_TEXT);
    drawText(10, ly + 36, "\xe2\x96\xa0 Probabilistic DS",      COL_GREEN);
    drawText(10, ly + 54, "\xe2\x86\x91\xe2\x86\x93 keys or click to navigate", COL_DIM);
    drawText(10, ly + 70, "R = regenerate with new seed",        COL_DIM);
}

// ─────────────────────────────────────────────────────────────
//  Main content panel
// ─────────────────────────────────────────────────────────────
void drawContent() {
    const int CW = scrW - SIDE_W - 20;
    const int CH = scrH - HEADER_H - 20;

    fillRect(CX - 10, 0, scrW - SIDE_W, scrH, COL_BG);

    if (gSelected < 0 || gSelected >= (int)gDemos.size()) return;
    const DemoResult& demo = gDemos[gSelected];

    // Title bar
    fillRect(CX - 10, 0, scrW - SIDE_W, HEADER_H, xcolor(18, 22, 32));
    drawText(CX, 22, demo.title, COL_ACCENT);
    drawLine(CX - 10, HEADER_H - 1, scrW, HEADER_H - 1, COL_BORDER);

    // Left 40% = text, right 60% = visualisation
    int textW = (CW * 2) / 5;
    int vizX  = CX + textW + 10;
    int vizW  = CW - textW - 20;
    int vizH  = CH;

    // Text lines (colour-coded by content)
    int ty = CY + 5;
    for (auto& line : demo.lines) {
        unsigned long col = COL_TEXT;
        if (line.find("O(")        != std::string::npos) col = COL_YELLOW;
        if (line.find("YES")       != std::string::npos) col = COL_GREEN;
        if (line.find("NO")        != std::string::npos ||
            line.find("WRONG")     != std::string::npos) col = COL_RED;
        if (line.find("PRIME")     != std::string::npos) col = COL_GREEN;
        if (line.find("COMPOSITE") != std::string::npos) col = COL_RED;
        if (line.find("Error")     != std::string::npos) col = COL_YELLOW;
        drawText(CX, ty, line, col);
        ty += 18;
        if (ty > CY + CH - 10) break;
    }

    // Column separator
    drawLine(CX + textW + 5, CY, CX + textW + 5, CY + CH, COL_BORDER);

    // Pick visualisation — priority order
    bool drew = false;

    if (!demo.pts.empty()) {
        int sz = std::min(vizW - 10, vizH - 10);
        drawScatter(demo.pts, demo.ptsIn, vizX, CY, sz);
        drew = true;
    }
    if (!demo.walk.empty()) {
        drawWalk(demo.walk, vizX, CY, vizW, vizH - 10);
        drew = true;
    }
    if (!demo.skipLanes.empty()) {
        drawSkipList(demo.skipLanes, vizX, CY, vizW, vizH - 10);
        drew = true;
    }
    if (!demo.bits.empty()) {
        drawBits(demo.bits, vizX, CY, vizW, vizH / 2);
        drew = true;
    }
    if (!demo.grid.empty()) {
        int gridY = demo.bits.empty() ? CY : CY + vizH / 2 + 10;
        drawGrid(demo.grid, demo.gridLabel, vizX, gridY, vizW, vizH / 2 - 10);
        drew = true;
    }
    if (!demo.bars.empty() && !drew) {
        drawBars(demo.bars, vizX, CY, vizW, vizH - 10);
        drew = true;
    }
    if (!drew && !demo.arr.empty()) {
        std::vector<std::pair<std::string,double>> ab;
        for (int v : demo.arr)
            ab.push_back({std::to_string(v), (double)v});
        drawBars(ab, vizX, CY, vizW, vizH - 10);
    }

    // Fall-through: bars that weren't drawn yet
    if (!demo.bars.empty() &&
        demo.pts.empty() && demo.walk.empty() &&
        demo.skipLanes.empty() && demo.bits.empty() && demo.grid.empty()) {
        drawBars(demo.bars, vizX, CY, vizW, vizH - 10);
    }

    // Navigation hint at bottom
    drawText(CX, scrH - 12,
             "\xe2\x86\x91/\xe2\x86\x93 or click sidebar  \xe2\x80\xa2"
             "  R to reseed  \xe2\x80\xa2  Q to quit",
             COL_DIM);
}

// ─────────────────────────────────────────────────────────────
int sidebarHitIndex(int mouseY) {
    int y = HEADER_H + 8;
    for (int i = 0; i < (int)gDemos.size(); ++i) {
        if (mouseY >= y - 2 && mouseY < y + 18) return i;
        y += 22;
    }
    return -1;
}
