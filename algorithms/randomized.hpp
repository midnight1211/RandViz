#pragma once
// ========================================================
// Randomized Algorithms (1-11)
//   1.  Fisher-Yates Shuffle
//   2.  Randomized Quicksort
//   3.  Randomized QuickSelect
//   4.  Reservoir Sampling
//   5.  Miller-Rabin Primality Test
//   6.  Karger's Min-Cut
//   7.  Freivalds' Algorithm
//   8.  Morris Approximate Counting
//   9.  Monte Carlo Pi
//   10. 2D Random Walk
//   11. Las Vegas Bogosort
// ========================================================
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

// --- 1. Fisher-Yates ------------------------------------
void fisherYatesShuffle(std::vector<int>& arr);

// --- 2. Randomized Quicksort ----------------------------
// Sorts arr[lo..hi] in-place; appends (i,j) swap pairs to swapLog.
void randQS(std::vector<int>& a, int lo, int hi, std::vector<std::pair<int,int>>& swapLog);

// --- 3. Randomized QuickSelect --------------------------
// Returns the k-th smallest element (0-indexed) in expected O(n).
int randQuickSelect(std::vector<int> a, int k);

// --- 4. Reservoir Sampling ------------------------------
std::vector<int> reservoirSample(const std::vector<int>& stream, int k);

// --- 5. Miller-Rabin ------------------------------------
bool millerRabin(uint64_t n, int rounds = 20);

// --- 6. Karger's Min-Cut --------------------------------
struct KargerGraph {
	std::vector<std::pair<int,int>> edges;
	int n;
};
int kargerMinCut(KargerGraph g);
int kargerRepeated(KargerGraph g, int iters);

// --- 7. Freivalds' Algorithm ----------------------------
using Matrix = std::vector<std::vector<int>>;
// Returns true iff A*B == C with error probability <= 2^-rounds.
bool freivalds(const Matrix& A, const Matrix& B, const Matrix& C, int rounds = 20);

// --- 8. Morris Approximate Counting ---------------------
struct MorrisCounter {
	int v = 0;
	void increment();
	double estimate() const;
};

// --- 9. Monte Carlo Pi ----------------------------------
struct MCPiResult {
	double pi;
	int inside, total;
	std::vector<std::pair<double,double>> pts;
	std::vector<bool> inCircle;
};
MCPiResult monteCarloPi(int n);

// --- 10. 2D Random Walk ---------------------------------
std::vector<std::pair<int,int>> randomWalk(int steps);

// --- 11. Las Vegas Bogosort -----------------------------
// Returns the number of shuffles needed until sorted.
int bogosort(std::vector<int> arr);
