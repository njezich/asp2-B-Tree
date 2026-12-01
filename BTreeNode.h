#ifndef _BTreeNode_h_
#define _BTreeNode_h_
#include <utility>
#include <iostream>
#include <string>

struct BTreeNode {
	int m;
	std::pair<int, std::string> *takmicari;
	BTreeNode** children;
	int n;
	bool leaf;

	BTreeNode(int m, bool leaf = true) : n(0), leaf(leaf) {
		if (m < 3) this->m = 3;
		else if (m > 10) this->m = 10;
		else this->m = m;
		children = new BTreeNode * [m];
		takmicari = new std::pair<int, std::string> [m];
		for (int i = 0; i < m; i++) children[i] = nullptr;

	}
};
#endif