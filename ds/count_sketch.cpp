#include "count_sketch.hpp"
#include "../rng.hpp"

#include <algorithm>

CountSketch::CountSketch(int w, int d) : w(w), d(d), table(d, std::vector<long long>(w, 0)), hseeds(d), sseeds(d) {
	for (auto& s : hseeds) s = gRng();
	for (auto& s : sseeds) s = gRng();
}

int CountSketch::hashIdx(const std::string& s, uint64_t seed) const {
	uint64_t h = seed;
	for (char c : s) {
		h ^= static_cast<uint8_t>(c);
		h *= 6364136223846793005ULL;
	}
	return static_cast<int>(h % static_cast<uint64_t>(w));
}

int CountSketch::sign(const std::string& s, uint64_t seed) const {
	uint64_t h = seed * 2654435761ULL;
	for (char c : s) {
		h ^= static_cast<uint8_t>(c);
		h *= 2246822519ULL;
	}
	return (h & 1) ? 1 : -1;
}

void CountSketch::add(const std::string& s, long long v) {
	for (int i = 0; i < d; ++i)
		table[i][hashIdx(s, hseeds[i])] += sign(s, sseeds[i]) * v;
}

long long CountSketch::estimate(const std::string& s) const {
	std::vector<long long> vals(d);
	for (int i = 0; i < d; ++i)
		vals[i] = sign(s, sseeds[i]) * table[i][hashIdx(s, hseeds[i])];
	std::sort(vals.begin(), vals.end());
	return vals[d / 2]; // median
}
