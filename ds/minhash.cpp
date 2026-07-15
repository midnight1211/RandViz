#include "minhash.hpp"
#include "../rng.hpp"

#include <algorithm>
#include <random>

MinHash::MinHash(int k) : k(k), sigs(k, UINT64_MAX), params(k) {
	std::uniform_int_distribution<uint64_t> d(1, UINT64_MAX);
	for (auto& [a, b] : params) {
		a = d(gRng) | 1; // ensure a is odd
		b = d(gRng);
	}
}

void MinHash::add(uint64_t elem) {
	for (int i = 0; i < k; ++i)
		sigs[i] = std::min(sigs[i], params[i].first * elem + params[i].second);
}

double MinHash::jaccard(const MinHash& a, const MinHash& b) {
	int eq = 0;
	for (int i = 0; i < a.k; ++i)
		if (a.sigs[i] == b.sigs[i]) ++eq;
	return static_cast<double>(eq) / a.k;
}
