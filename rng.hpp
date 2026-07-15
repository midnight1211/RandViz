#pragma once
#include <random>

// Single global 64-bit Mersenne Twister shared across all TUs.
// Declared extern here; defined once in rng.cpp.
extern std::mt19937_64 gRng;
