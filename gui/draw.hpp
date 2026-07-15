#pragma once
// ============================================================
// Xlib drawing helpers and high-level panel renderers.
// All functions use the global dpy / win / gc defined in main.cpp.
// ============================================================
#include <string>
#include <utility>
#include <vector>
 
// ── Layout constants ─────────────────────────────────────────
static constexpr int SIDE_W   = 260;  // sidebar width
static constexpr int HEADER_H = 50;   // top header height
 
// Content area origin and extents (recomputed from scrW/scrH each frame)
// These are exposed so draw.cpp and main.cpp share the same values.
extern int scrW, scrH;
 
// Computed content bounds (set in drawContent)
static constexpr int CX = SIDE_W + 10;
static constexpr int CY = HEADER_H + 10;
 
// ── Primitive helpers ────────────────────────────────────────
void drawText (int x, int y, const std::string& s, unsigned long col,
               bool center = false);
void fillRect (int x, int y, int w, int h, unsigned long col);
void drawRect (int x, int y, int w, int h, unsigned long col);
void drawLine (int x1, int y1, int x2, int y2, unsigned long col);
 
// ── Chart / visualisation renderers ─────────────────────────
void drawBars    (const std::vector<std::pair<std::string,double>>& bars,
                  int ox, int oy, int w, int h);
 
void drawScatter (const std::vector<std::pair<double,double>>& pts,
                  const std::vector<bool>& inCircle,
                  int ox, int oy, int sz);
 
void drawWalk    (const std::vector<std::pair<int,int>>& walk,
                  int ox, int oy, int w, int h);
 
void drawSkipList(const std::vector<std::pair<int,int>>& lanes,
                  int ox, int oy, int w, int h);
 
void drawBits    (const std::vector<bool>& bits,
                  int ox, int oy, int w, int h);
 
void drawGrid    (const std::vector<std::vector<int>>& grid,
                  const std::string& label,
                  int ox, int oy, int w, int h);
 
// ── Top-level panel renderers ────────────────────────────────
void drawSidebar ();
void drawContent ();
 
// Returns the demo index hit by a click at mouseY, or -1.
int sidebarHitIndex(int mouseY);
