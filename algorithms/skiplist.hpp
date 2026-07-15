#pragma once
// ========================================================
// Skip List - Probabilistic alternative to balanced BSTs
// Each element is promoted to a higher level with probability 0.5.
// Expected O(log n) search, insert, and delete.
// ========================================================
#include <climits>
#include <utility>
#include <vector>

static constexpr int SL_MAX_LEVEL = 16;

struct SLNode {
	int key;
	std::vector<SLNode*> fwd;
	SLNode(int k, int lvl) : key(k), fwd(lvl + 1, nullptr) {}
};

struct SkipList {
	SLNode* head;
	int level = 0;

	SkipList();
	~SkipList();

	void insert(int k);
	bool find(int k) const;

	// Returns (key, max_level) pairs for every node, in key order.
	std::vector<std::pair<int, int>> lanes() const;

private:
	int randLevel();
};
