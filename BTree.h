#ifndef _b_tree_h_
#define _b_tree_h_
#include "BTreeNode.h"
class BTree {
	BTreeNode* root;
	int m;
	BTree(int m) : m(m) {
		root = nullptr;
	}
	void split_child(BTreeNode* x, int i) {
		BTreeNode* y = x->children[i];
		BTreeNode* z = new BTreeNode(m, y->leaf);
		z->n = m / 2 - 1;

		for (int j = 0; j < m / 2 - 1; j++) {
			z->takmicari[j] = y->takmicari[j + m / 2];
		}
		if (y->leaf == false) {
			for (int j = 0; j < m / 2 - 1; j++) {
				z->children[j] = y->children[j + m / 2];
			}
		}

		y->n = m / 2 - 1;

		for (int j = x->n-1; j >= i + 1; j--) {
			x->takmicari[j + 1] = x->takmicari[j];
		}
		x->takmicari[i] = y->takmicari[m / 2 - 1];
		x->n++;
	}
	void insertNonFull(BTreeNode* x, std::pair<int, std::string> takmicar) {
		int i = x->n - 1;
		if (x->leaf == true) {
			while (i >= 0 && takmicar < x->takmicari[i]) {
				x->takmicari[i + 1] = x->takmicari[i];
				i--;
			}
			x->takmicari[i + 1] = takmicar;
			x->n++;
		}
		else {
			while (i >= 0 && takmicar < x->takmicari[i]) i--;

			i++;
			if (x->children[i]->n == m - 1) {
				//ako je full
				split_child(x, i);
				if (takmicar > x->takmicari[i]) i++;
			}
			insertNonFull(x->children[i], takmicar);

		}
	}
	void insert(std::pair<int, std::string> key){
		if (root->n == m - 1) {
			BTreeNode* s = new BTreeNode(m, false);
			//bottom up
			s->children[0] = root;
			root = s;
			split_child(s, 0);
			insertNonFull(s, key);
		}
		else insertNonFull(root, key);
	}
	// ^^^ insert ^^^
};
#endif;