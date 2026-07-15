#pragma once
// ========================================================
// MinHash
// Estimates Jaccard similarity J(A, B) = |A∩B|/|A∪B| using
// k independent min-hash functions. Standard error: 1/√k.
// ========================================================
#include <cstdint>
#include <climits>
#include <utility>
#include <vector>

struct MinHash {
	int k;
	std::vector<uint64_t> sigs; 				// minimum values per hash
	std::vector<std::pair<uint64_t, uint64_t>> params; 	// (a, b) linear hash params
	
	explicit MinHash(int k = 64);

	void add(uint64_t elem);

	// Returns the estimated Jaccard similarity of two MinHash signatures.
	static double jaccard(const MinHash& a, const MinHash& b);
};
