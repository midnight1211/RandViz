#include "treap.hpp"
#include "../rng.hpp"

TreapNode* Treap::newNode(int k) {
	auto* n = new TreapNode{k, (int)(gRng() & 0x7fffffff)};
	allNodes_.push_back(n);
	return n;
}

void Treap::split(TreapNode* t, int k, TreapNode*& l, TreapNode*& r) {
	if (!t) { l = r = nullptr; return; }
	if (t->key <= k) {
		split(t->right, k, t->right, r);
		l = t;
	} else {
		split(t->left, k, l, t->left);
		r = t;
	}
}

TreapNode* Treap::merge(TreapNode* l, TreapNode* r) {
	if (!l) return r;
	if (!r) return l;
	if (l->prio > r->prio) {
		l->right = merge(l->right, r);
		return l;
	} else {
		r->left = merge(l, r->left);
		return r;
	}
}

void Treap::insert(int k) {
	TreapNode *l, *r;
	split(root, k - 1, l, r);
	root = merge(merge(l, newNode(k)), r);
}

bool Treap::find(int k) const {
	const TreapNode* n = root;
	while (n) {
		if (k == n->key) return true;
		n = (k < n->key) ? n->left : n->right;
	}
	return false;
}

void Treap::inorder(TreapNode* n, std::vector<int>& out) const {
	if (!n) return;
	inorder(n->left, out);
	out.push_back(n->key);
	inorder(n->right, out);
}

Treap::~Treap() {
	for (auto* p : allNodes_) delete p;
}
