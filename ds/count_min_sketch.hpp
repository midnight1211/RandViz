#pragma once
// ========================================================
// Count-Min Sketch
// Sub-linear frequency estimation: never underestimates,
// overestimates by at most ε * n with probability 1-δ.
// Space: O(1/ε - log 1/δ)
// ========================================================
#include <cstdint>
#include <climits>
#include <string>
#include <vector>

struct CountMinSketch {
	int w; // width  (columns)
	int d; // depth  (rows / hash functions)
	std::vector<std::vector<int>> table;
	std::vector<uint64_t>         seeds;

	CountMinSketch(int w, int d);

	void add(const std::string& s, int count = 1);
	int estimate(const std::string& s) const;

private:
	uint64_t hash(const std::string& s, uint64_t seed) const;
};
