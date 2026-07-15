#pragma once
// ========================================================
// Cuckoo Filter
// Like a Bloom Filter but supports deletion.
// Uses two candidate buckets per fingerprint + cuckoo eviction.
// ========================================================
#include <array>
#include <cstdint>
#include <string>
#include <vector>

struct CuckooFilter {
	static constexpr int BUCKET_SIZE = 4;
	static constexpr int MAX_KICKS   = 500;

	int numBuckets;
	std::vector<std::array<uint8_t, BUCKET_SIZE>> buckets;

	explicit CuckooFilter(int nb = 64);

	// Returns false if the filter is too full to insert.
	bool insert(const std::string& s);
	bool contains(const std::string& s) const;

	double loadFactor() const;

private:
	uint8_t  fingerprint(uint64_t h) const;
	uint64_t h1(const std::string& s) const;
	uint64_t h2(uint64_t i1, uint8_t fp) const;
	bool     insertFp(int bucketIdx, uint8_t fp);
};
