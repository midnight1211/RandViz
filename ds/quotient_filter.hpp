#pragma once
// ============================================================================
// Quotient Filter
// Cache-friendly membership filter; supports deletion and merge.
// Splits each hash into q-bit quotient (slot index) and
// r-bit remainder (stored value).
// ============================================================================
#include <cstdint>
#include <string>
#include <vector>

struct QuotientFilter {
	int q;	// quotient bits - table has 2^q slots.
	int r;	// remainder bits - stored per occupied slot.
	
	struct Slot {
		bool	 occupied	= false;
		bool	 continuation	= false;
		bool	 shifted	= false;
		uint32_t rem		= 0;
	};
	std::vector<Slot> table;

	QuotientFilter(int q = 8, int r = 8);

	bool insert(const std::string& s);
	bool contains(const std::string& s) const;
	int countUsed() const;

private:
	uint64_t hashStr(const std::string& s) const;
	int      quot(uint64_t h) const;
	uint32_t remainder(uint64_t h) const;
};
