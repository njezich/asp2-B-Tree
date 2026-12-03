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

void BTree::remove(std::pair<int, std::string> key)
{
    if (root == nullptr) return;

    remove(root, key);

    if (root->n == 0) {
        BTreeNode* tmp = root;
        if (root->leaf) {
            root = nullptr;
        }
        else {
            root = root->children.front();
            
        }

        delete tmp;
        
    }
}

void BTree::remove(BTreeNode* x, std::pair<int, std::string> key)
{
    int index = 0;

    while (index < x->n && x->takmicari[index] < key)
        index++;

    if (index < x->n && x->takmicari[index] == key) {
        if (x->leaf)
            removeFromLeaf(x, index);
        else
            removeFromNonLeaf(x, index);
    }
    else {
        if (x->leaf)
            return;

        bool flag = (index == x->n);

        if (x->children[index]->n == min_degree())
            fill(x, index);

        if (flag && index > x->n)
            remove(x->children[index - 1], key);
        else
            remove(x->children[index], key);
    }
}

void BTree::removeFromNonLeaf(BTreeNode* x, int index)
{
    if (x->children[index]->n > min_degree()) {
        std::pair<int, std::string> pred = prethodnik(x, index);
        x->takmicari[index] = pred;
        remove(x->children[index], pred);
    }
    else if (x->children[index + 1]->n > min_degree()) {
        std::pair<int, std::string> sled = sledbenik(x, index);
        x->takmicari[index] = sled;
        remove(x->children[index + 1], sled);
    }
    else {
        auto key = x->takmicari[index];
        merge(x, index);
        remove(x->children[index], key);
    }
}
void BTree::removeFromLeaf(BTreeNode* x, int index)
{
    x->takmicari.erase(x->takmicari.begin() + index);
    x->n--;
}

void BTree::fill(BTreeNode* x, int index)
{
    int min = min_degree();
    if (index != 0 && x->children[index - 1]->n > min) {
        borrowFromLeft(x, index);
    }
    else if (index != x->n && x->children[index + 1]->n > min) {
        borrowFromRight(x, index);
    }
    else if (index != 0) merge(x, index-1);
    else merge(x, index);
}

void BTree::merge(BTreeNode* x, int index)
{
    BTreeNode* left = x->children[index];
    BTreeNode* right = x->children[index + 1];

    left->takmicari.insert(left->takmicari.end(), x->takmicari[index]);
    left->takmicari.insert(left->takmicari.end(), right->takmicari.begin(), right->takmicari.end());

    if (!right->leaf) {
        left->children.insert(left->children.end(), right->children.begin(), right->children.end());
    }

    left->n += right->n + 1;

    x->takmicari.erase(x->takmicari.begin() + index);
    x->children.erase(x->children.begin() + index + 1);
    x->n--;
    delete right;
}
    

void BTree::borrowFromLeft(BTreeNode* x, int index)
{
    BTreeNode* child = x->children[index];
    BTreeNode* sibling = x->children[index - 1];
    child->takmicari.insert(child->takmicari.begin(), x->takmicari[index-1]);
    
    x->takmicari[index - 1] = sibling->takmicari.back();
    sibling->takmicari.pop_back();
    
    if (!child->leaf) {
        child->children.insert(child->children.begin(), sibling->children.back());

        sibling->children.pop_back();
    }
    
    
    child->n++;
    sibling->n--;

}
void BTree :: borrowFromRight(BTreeNode* x, int index)
{
    BTreeNode* child = x->children[index];
    BTreeNode* sibling = x->children[index + 1];

    child->takmicari.insert(child->takmicari.end(), x->takmicari[index]);

    x->takmicari[index] = sibling->takmicari[0];
    sibling->takmicari.erase(sibling->takmicari.begin());

    if (!child->leaf) {
        child->children.push_back(sibling->children.front());

        sibling->children.erase(sibling->children.begin());
    }
    child->n++;
    sibling->n--;

}

std::pair<int, std::string> BTree::prethodnik(BTreeNode* x, int index)
{
    BTreeNode* cur = x->children[index];
    while (!cur->leaf) cur = cur->children.back();
    return cur->takmicari.back();
}

std::pair<int, std::string> BTree::sledbenik(BTreeNode* x, int index)
{
    BTreeNode* cur = x->children[index+1];
    while (!cur->leaf) cur = cur->children.front();
    return cur->takmicari.front();
}
