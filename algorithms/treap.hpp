#pragma once
// ========================================================
// Treap - Randomized Binary Search Tree
// Maintains BST order by key and heap order by random priority.
// Expected O(log n) for insert, find, and delete.
// ========================================================
#include <vector>

struct TreapNode {
	int key, prio;
	TreapNode* left  = nullptr;
	TreapNode* right = nullptr;
};

struct Treap {
	TreapNode* root = nullptr;

	void insert(int k);
	bool find(int k) const;
	void inorder(TreapNode* n, std::vector<int>& out) const;
	~Treap();

private:
	std::vector<TreapNode*> allNodes_; // owns all allocated nodes
		
	TreapNode* newNode(int k);
	void split(TreapNode* t, int k, TreapNode*& l, TreapNode*& r);
	TreapNode* merge(TreapNode* l, TreapNode* r);
};
