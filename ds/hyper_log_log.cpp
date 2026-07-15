#include "hyper_log_log.hpp"

#include <cmath>

HyperLogLog::HyperLogLog(int b) : b(b), m(1 << b), regs(1 << b, 0) {
	if	(m == 16) alpha = 0.673;
	else if (m == 32) alpha = 0.697;
	else if (m == 64) alpha = 0.709;
	else		  alpha = 0.7213 / (1.0 + 1.079 / m);
}

void HyperLogLog::add(uint64_t hashVal) {
	int idx = static_cast<int>(hashVal >> (64 - b));
	uint64_t rest = (hashVal << b) | ((1ULL << b) - 1);
	uint8_t lz = (rest == 0)
		? static_cast<uint8_t>(64 - b)
		: static_cast<uint8_t>(__builtin_clzll(rest) + 1);
	regs[idx] = std::max(regs[idx], lz);
}

void HyperLogLog::addStr(const std::string& s) {
	uint64_t h = 0x14650fb0739d038ULL;
	for (char c : s) {
		h ^= static_cast<uint8_t>(c);
		h = h * 6364136223846793005ULL + 1442695040888963407ULL;
	}
	add(h);
}

double HyperLogLog::estimate() const {
	double sum = 0.0;
	for (auto r : regs)
		sum += std::pow(2.0, -static_cast<int>(r));

	double E = alpha * m * m / sum;

	// Small-range correction: linear counting
	if (E <= 2.5 * m) {
		int zeros = 0;
		for (auto r : regs) if (r == 0) ++zeros;
		if (zeros) E = m * std::log(static_cast<double>(m) / zeros);
	}
	return E;
}
