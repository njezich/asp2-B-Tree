#include "BTree.h"

void BTree::insert(std::pair<int, std::string> key)
{
	if (root == nullptr) {
		root = new BTreeNode;
        root->takmicari.push_back(key);
        root->n = 1;
        return;
	}

	if (root->n == m - 1) {
		BTreeNode* newroot = new BTreeNode(false);
        newroot->children.push_back(root);
		root = newroot;

		split_child(newroot, 0);
		insertNonFull(newroot, key);
	}
	else {
		insertNonFull(root, key);
	}
}

void BTree::insertNonFull(BTreeNode* x, std::pair<int, std::string> key)
{
    int i = x->n - 1;
    
    if (x->leaf) {
        while (i >= 0 && key < x->takmicari[i]) i--;
        
        x->takmicari.insert(x->takmicari.begin() + (i + 1), key);
        x->n++;
    }
    else {
        while (i >= 0 && key < x->takmicari[i]) i--;
        i++;

        if (x->children[i]->n == m - 1) {
            split_child(x, i);
            if (key > x->takmicari[i]) i++;
        }

        insertNonFull(x->children[i], key);
    }
}

void BTree::split_child(BTreeNode* x, int i)
{
    BTreeNode* y = x->children[i];
    BTreeNode* z = new BTreeNode;

    z->leaf = y->leaf;

    int mid = min_degree();

    for (int j = mid+1; j < y->n; j++) {
        z->takmicari.push_back(y->takmicari[j]);
    }

    if (!y->leaf) {
        for (int j = mid+1; j <= y->n; j++) {
            z->children.push_back(y->children[j]);
        }
    }

    auto median = y->takmicari[mid];

    y->takmicari.resize(mid);

    if (!y->leaf)
        y->children.resize(mid + 1);

    y->n = y->takmicari.size();
    z->n = z->takmicari.size();

    x->children.insert(x->children.begin() + (i + 1), z);
    x->takmicari.insert(x->takmicari.begin() + i, median);

    x->n++;
}

void BTree::borrowFromPrev(BTreeNode* x, int index)
{
    BTreeNode* child = x->children[index];
    BTreeNode* sibling = x->children[index -1];


}
