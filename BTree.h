#ifndef BTREE_H
#define BTREE_H

#include "BTreeNode.h"
#include <iostream>
#include <queue>

class BTree {
public:
    BTreeNode* root;
    int m;

    BTree(int m) : root(nullptr), m(m) {}
    int min_degree() const { return (m + 1) / 2 - 1; }
    void insert(std::pair<int, std::string> key);
    void insertNonFull(BTreeNode* x, std::pair<int, std::string> key);
    void split_child(BTreeNode* x, int i);

    void remove(std::pair<int, std::string> key);
    void remove(BTreeNode* x, std::pair<int, std::string> key);

    void removeFromLeaf(BTreeNode* x, int index);
    void removeFromNonLeaf(BTreeNode* x, int index);

    void fill(BTreeNode* x, int index);
    void merge(BTreeNode* x, int index);

    void borrowFromLeft(BTreeNode* x, int index);
    void borrowFromRight(BTreeNode* x, int index);

    std::pair<int, std::string> prethodnik(BTreeNode* x, int index);
    std::pair<int, std::string> sledbenik(BTreeNode* x, int index);
    //komentar
    void print()
    {
        if (root == nullptr) {
            std::cout << "Stablo je prazno.\n";
            return;
        }

        std::queue<BTreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int size = q.size();

            while (size--) {
                BTreeNode* cur = q.front();
                q.pop();

                std::cout << "[ ";
                for (auto& t : cur->takmicari)
                    std::cout << t.first << " ";
                std::cout << "] ";

                for (auto child : cur->children)
                    q.push(child);
            }

            std::cout << '\n';
        }
    }
};

#endif