#pragma once
// ========================================================
// Bloom Filter
// Space-efficient set membership with tunable false-positive rate.
// No false negatives. Does not support deletion.
// ========================================================
#include <cstdint>
#include <string>
#include <vector>

struct BloomFilter {
	int m; // number of bits
	int k; // number of hash functions
	std::vector<bool>     bits;
	std::vector<uint64_t> seeds;

	BloomFilter(int m, int k);

	void add(const std::string& s);
	bool contains(const std::string& s) const;

	// Estimate current false-positive rate based on bit density.
	double fpRate() const;

private:
	uint64_t hash(const std::string& s, uint64_t seed) const;
};
