// Iterator — hand-rolled GoF-style + STL-style on a tree.
//
// Build:  g++ -std=c++17 -O2 -Wall iterator.cpp -o iterator && ./iterator

#include <iostream>
#include <memory>
#include <stack>
#include <vector>

template <typename T>
class IIterator {
public:
    virtual ~IIterator() = default;
    virtual bool hasNext() const = 0;
    virtual T    next() = 0;
};

struct TreeNode {
    int value;
    std::vector<std::unique_ptr<TreeNode>> children;
    explicit TreeNode(int v) : value(v) {}
};

class TreeDfsIterator : public IIterator<int> {
    std::stack<TreeNode*> stack_;
public:
    explicit TreeDfsIterator(TreeNode* root) { if (root) stack_.push(root); }
    bool hasNext() const override { return !stack_.empty(); }
    int  next() override {
        TreeNode* n = stack_.top();
        stack_.pop();
        for (auto it = n->children.rbegin(); it != n->children.rend(); ++it) {
            stack_.push(it->get());
        }
        return n->value;
    }
};

class Tree {
    std::unique_ptr<TreeNode> root_;
public:
    void setRoot(std::unique_ptr<TreeNode> r) { root_ = std::move(r); }
    std::unique_ptr<IIterator<int>> dfsIterator() const {
        return std::make_unique<TreeDfsIterator>(root_.get());
    }
};

int main() {
    auto root = std::make_unique<TreeNode>(1);
    root->children.push_back(std::make_unique<TreeNode>(2));
    root->children.push_back(std::make_unique<TreeNode>(3));
    root->children[0]->children.push_back(std::make_unique<TreeNode>(4));
    root->children[0]->children.push_back(std::make_unique<TreeNode>(5));
    root->children[1]->children.push_back(std::make_unique<TreeNode>(6));

    Tree t;
    t.setRoot(std::move(root));

    auto it = t.dfsIterator();
    std::cout << "DFS: ";
    while (it->hasNext()) std::cout << it->next() << ' ';
    std::cout << '\n';
}
