#include "count_min_sketch.hpp"
#include "../rng.hpp"

CountMinSketch::CountMinSketch(int w, int d) : w(w), d(d), table(d, std::vector<int>(w, 0)), seeds(d) {
	for (auto& s : seeds)
		s = gRng();
}

uint64_t CountMinSketch::hash(const std::string& s, uint64_t seed) const {
	uint64_t h = seed;
	for (char c : s) {
		h ^= static_cast<uint8_t>(c);
		h *= 6364136223846793005ULL;
	}
	return h % static_cast<uint64_t>(w);
}

void CountMinSketch::add(const std::string& s, int count) {
	for (int i = 0; i < d; ++i)
		table[i][hash(s, seeds[i])] += count;
}

int CountMinSketch::estimate(const std::string& s) const {
	int mn = INT_MAX;
	for (int i = 0; i < d; ++i)
		mn = std::min(mn, table[i][hash(s, seeds[i])]);
	return mn;
}
