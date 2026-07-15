#pragma once
// ========================================================
// HyperLogLog
// Estimates the cardinality of a multiset using O(n) bytes
// where m = 2^b registers. Standard error ≈ 1.04/√m.
// ========================================================
#include <cstdint>
#include <string>
#include <vector>

struct HyperLogLog {
	int b;		// index bits
	int m;		// number of registers = 2^b
	std::vector<uint8_t> regs;
	double alpha;

	explicit HyperLogLog(int b = 8);

	void add(uint64_t hashVal);
	void addStr(const std::string& s);
	double estimate() const;
};
