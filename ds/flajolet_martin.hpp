#pragma once
// ========================================================
// Flajolet-Martin Distinct Count
// Predecessor of HyperLogLog. Estimates cardinality using
// the position of the lowest set bit in hashed values.
// Space: O(log n) bits per hash function.
// ========================================================
#include <cstdint>
#include <vector>

struct FlajoletMartin {
	int numHash;
	std::vector<uint64_t> bitmaps;
	std::vector<uint64_t> seeds;

	explicit FlajoletMartin(int numHash = 8);

	void   add(uint64_t x);
	double estimate() const;
};
