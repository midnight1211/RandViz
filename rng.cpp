#include "rng.hpp"
#include <random>

std::mt19937_64 gRng{std::random_device{}()};
