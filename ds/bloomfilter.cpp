#include "bloomfilter.hpp"
#include "../rng.hpp"

#include <cmath>

BloomFilter::BloomFilter(int m, int k)
    	: m(m), k(k), bits(m, false), seeds(k) {
    	for (auto& s : seeds) s = gRng();
}

uint64_t BloomFilter::hash(const std::string& s, uint64_t seed) const {
	// FNV-1a seeded variant
	uint64_t h = seed ^ 0xcbf29ce484222325ULL;
	for (char c : s) {
		h ^= static_cast<uint8_t>(c);
		h *= 0x100000001b3ULL;
	}
	return h % static_cast<uint64_t>(m);
}

void BloomFilter::add(const std::string& s) {
	for (auto seed : seeds)
		bits[hash(s, seed)] = true;
}

bool BloomFilter::contains(const std::string& s) const {
	for (auto seed : seeds)
		if (!bits[hash(s, seed)]) return false;
	return true;
}

double BloomFilter::fpRate() const {
	int set = 0;
	for (bool b : bits) if (b) ++set;
	return std::pow(static_cast<double>(set) / m, k);
}
