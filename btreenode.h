#ifndef BTREENODE_H
#define BTREENODE_H

#include <vector>
#include <string>
#include <utility>

class BTreeNode {
public:
    bool leaf;
    int n;
    std::vector<std::pair<int, std::string>> takmicari;
    std::vector<BTreeNode*> children;

    BTreeNode(bool leaf=true) : leaf(leaf), n(0) {}
   
};

#endif