#include "flajolet_martin.hpp"
#include "../rng.hpp"

#include <algorithm>
#include <cmath>

FlajoletMartin::FlajoletMartin(int numHash) : numHash(numHash), bitmaps(numHash, 0), seeds(numHash) {
	for (auto& s : seeds) s = gRng();
}

void FlajoletMartin::add(uint64_t x) {
	for (int i = 0; i < numHash; ++i) {
		uint64_t h = seeds[i] ^ x;
		h ^= h >> 33;
		h *= 0xff51afd7ed558ccdULL;
		h ^= h >> 33;
		int lsb = __builtin_ctzll(h == 0 ? 1 : h);
		bitmaps[i] |= (1ULL << std::min(lsb, 63));
	}
}

double FlajoletMartin::estimate() const {
	double sum = 0.0;
	for (auto bm : bitmaps) {
		int R = 0;
		uint64_t v = bm;
		while (v & 1) { ++R; v >>= 1; }
		sum += R;
	}
	// Correction factor 0.77351 from the original paper
	return std::pow(2.0, sum / numHash) / 0.77351;
}
