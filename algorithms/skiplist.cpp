#include "skiplist.hpp"
#include "../rng.hpp"

#include <random>

SkipList::SkipList() : head(new SLNode(INT_MIN, SL_MAX_LEVEL)) {}

SkipList::~SkipList() {
	SLNode* cur = head;
	while (cur) {
		SLNode* nx = cur->fwd[0];
		delete cur;
		cur = nx;
	}
}

int SkipList::randLevel() {
	int lvl = 0;
	while (lvl < SL_MAX_LEVEL && std::bernoulli_distribution(0.5)(gRng))
		++lvl;
	return lvl;
}

void SkipList::insert(int k) {
	std::vector<SLNode*> upd(SL_MAX_LEVEL + 1);
	SLNode* cur = head;

	for (int i = level; i >= 0; --i) {
		while (cur->fwd[i] && cur->fwd[i]->key < k)
			cur = cur->fwd[i];
		upd[i] = cur;
	}

	int nl = randLevel();
	if (nl > level) {
		for (int i = level + 1; i <= nl; ++i)
			upd[i] = head;
		level = nl;
	}

	SLNode* nn = new SLNode(k, nl);
	for (int i = 0; i <= nl; ++i) {
		nn->fwd[i] = upd[i]->fwd[i];
		upd[i]->fwd[i] = nn;
	}
}

bool SkipList::find(int k) const {
	const SLNode* cur = head;
	for (int i = level; i >= 0; --i)
		while (cur->fwd[i] && cur->fwd[i]->key < k)
			cur = cur->fwd[i];
	cur = cur->fwd[0];
	return cur && cur->key == k;
}

std::vector<std::pair<int, int>> SkipList::lanes() const {
	std::vector<std::pair<int, int>> out;
	const SLNode* c = head->fwd[0];
	while (c) {
		out.push_back({c->key, (int)c->fwd.size() - 1});
		c = c->fwd[0];
	}
	return out;
}
