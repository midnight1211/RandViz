#include "quotient_filter.hpp"

QuotientFilter::QuotientFilter(int q, int r) : q(q), r(r), table(1 << q) {}

uint64_t QuotientFilter::hashStr(const std::string& s) const {
	uint64_t h = 0x9e3779b97f4a7c15ULL;
	for (char c : s) {
		h ^= static_cast<uint8_t>(c);
		h = (h << 5) + h + static_cast<uint8_t>(c);
	}
	return h & ((1ULL << (q + r)) - 1);
}

int QuotientFilter::quot(uint64_t h) const {
    return static_cast<int>(h >> r);
}

uint32_t QuotientFilter::remainder(uint64_t h) const {
    return static_cast<uint32_t>(h & ((1u << r) - 1));
}

bool QuotientFilter::insert(const std::string& s) {
    uint64_t h  = hashStr(s);
    int      qi = quot(h);
    uint32_t rm = remainder(h);

    table[qi].occupied = true;

    // Linear-probe to find an empty or matching slot
    int pos = qi;
    int cap = 1 << q;
    while (table[pos].rem != 0 && table[pos].rem != rm)
        pos = (pos + 1) % cap;

    table[pos].rem          = rm;
    table[pos].shifted      = (pos != qi);
    table[pos].continuation = true;
    return true;
}

bool QuotientFilter::contains(const std::string& s) const {
    uint64_t h  = hashStr(s);
    int      qi = quot(h);
    uint32_t rm = remainder(h);

    if (!table[qi].occupied) return false;

    int cap = 1 << q;
    int pos = qi;
    while (pos < cap) {
        if (table[pos].rem == rm) return true;
        ++pos;
    }
    return false;
}

int QuotientFilter::countUsed() const {
    int c = 0;
    for (const auto& s : table) if (s.rem) ++c;
    return c;
}
