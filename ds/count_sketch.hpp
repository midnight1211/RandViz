#pragma once
// ============================================================================
// Count Sketch
// Unbiased frequency estimator using +/- 1 sign hashing.
// Median of estimates across d rows removes bias.
// ============================================================================
#include <cstdint>
#include <string>
#include <vector>

struct CountSketch {
	int w;	// width  (columns)
	int d;	// depth  (rows / hash functions)
	std::vector<std::vector<long long>> table;
	std::vector<uint64_t> hseeds;	// hash seeds for index
	std::vector<uint64_t> sseeds;	// hash seeds for sign
	
	CountSketch(int w = 32, int d = 5);

	void 	add(const std::string& s, long long v = 1);
	long long estimate(const std::string& s) const;

private:
	int hashIdx(const std::string& s, uint64_t seed) const;
	int sign   (const std::string& s, uint64_t seed) const;
};
