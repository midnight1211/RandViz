#pragma once
// ========================================================
// Demo builder - populates gDemos and tracks the selected index.
// Call buildDemos() on startup and whenever the RNG is reseeded.
// ========================================================
#include "demo_result.hpp"
#include <vector>

extern std::vector<DemoResult> gDemos;
extern int                     gSelected;

// (Re)builds all demos using the current gRng state.
void buildDemos();
