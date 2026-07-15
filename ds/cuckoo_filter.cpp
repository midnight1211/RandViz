#include "cuckoo_filter.hpp"
#include "../rng.hpp"

#include <algorithm>
#include <random>

CuckooFilter::CuckooFilter(int nb) : numBuckets(nb), buckets(nb) {
	for (auto& b : buckets) b.fill(0);
}

uint8_t CuckooFilter::fingerprint(uint64_t h) const {
	return std::max(static_cast<uint8_t>(1), static_cast<uint8_t>(h & 0xFF));
}

uint64_t CuckooFilter::h1(const std::string& s) const {
	uint64_t h = 0xdeadbeefULL;
	for (char c : s) {
		h ^= static_cast<uint8_t>(c);
		h *= 1099511628211ULL;
	}
	return h % static_cast<uint64_t>(numBuckets);
}

uint64_t CuckooFilter::h2(uint64_t i1, uint8_t fp) const {
	return (i1 ^ (static_cast<uint64_t>(fp) * 0x5bd1e995ULL))
		% static_cast<uint64_t>(numBuckets);
}

bool CuckooFilter::insertFp(int i, uint8_t fp) {
	for (auto& slot : buckets[i])
		if (slot == 0) { slot = fp; return true; }
	return false;
}

bool CuckooFilter::insert(const std::string& s) {
	uint64_t i1 = h1(s);
	uint8_t  fp = fingerprint(i1);
	uint64_t i2 = h2(i1, fp);

	if (insertFp(static_cast<int>(i1), fp) || insertFp(static_cast<int>(i2), fp))
		return true;

	// Cuckoo eviction
	uint64_t cur = (gRng() & 1) ? i1 : i2;
	for (int n = 0; n < MAX_KICKS; ++n) {
		std::uniform_int_distribution<int> d(0, BUCKET_SIZE - 1);
		int slot = d(gRng);
		std::swap(fp, buckets[cur][slot]);
		cur = h2(cur, fp);
		if (insertFp(static_cast<int>(cur), fp)) return true;
	}
	return false; // filter too full
}

bool CuckooFilter::contains(const std::string& s) const {
	uint64_t i1 = h1(s);
	uint8_t  fp = fingerprint(i1);
	uint64_t i2 = h2(i1, fp);

	for (auto v : buckets[i1]) if (v == fp) return true;
	for (auto v : buckets[i2]) if (v == fp) return true;
	return false;
}

double CuckooFilter::loadFactor() const {
	int cnt = 0;
	for (auto& b : buckets)
		for (auto v : b) if (v) ++cnt;
	return static_cast<double>(cnt) / (numBuckets * BUCKET_SIZE);
}
