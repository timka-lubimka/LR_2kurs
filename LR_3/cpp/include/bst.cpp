#include "bst.h"
#include <queue>
#include <stack>
namespace lr3 {
BST::~BST() { clear(); }
bool BST::insert(int value) {
    Node **current = &root_;
    while (*current) {
        if ((*current)->value == value) {
            return false;
        }
        current = value < (*current)->value ? &(*current)->left : &(*current)->right;
    }
    *current = new Node{value};
    ++count_;
    return true;
}
bool BST::contains(int value) const {
    auto *node = root_;
    while (node) {
        if (node->value == value) {
            return true;
        }
        node = value < node->value ? node->left : node->right;
    }
    return false;
}
std::deque<int> BST::in_order() const {
    std::deque<int> values;
    std::stack<const Node *> nodes;
    const Node *current = root_;
    while (current || !nodes.empty()) {
        while (current) {
            nodes.push(current);
            current = current->left;
        }
        current = nodes.top();
        nodes.pop();
        values.push_back(current->value);
        current = current->right;
    }
    return values;
}
std::deque<int> BST::pre_order() const {
    std::deque<int> values;
    if (!root_) {
        return values;
    }
    std::stack<const Node *> stack;
    stack.push(root_);
    while (!stack.empty()) {
        auto *node = stack.top();
        stack.pop();
        values.push_back(node->value);
        if (node->right) {
            stack.push(node->right);
        }
        if (node->left) {
            stack.push(node->left);
        }
    }
    return values;
}
std::deque<int> BST::right_view() const {
    std::deque<int> values;
    if (!root_) {
        return values;
    }
    std::queue<const Node *> pending;
    pending.push(root_);
    while (!pending.empty()) {
        auto level = pending.size();
        for (std::size_t i = 0; i < level; ++i) {
            auto *node = pending.front();
            pending.pop();
            if (i + 1 == level) {
                values.push_back(node->value);
            }
            if (node->left) {
                pending.push(node->left);
            }
            if (node->right) {
                pending.push(node->right);
            }
        }
    }
    return values;
}
void BST::clear() noexcept {
    if (!root_) {
        return;
    }
    std::stack<Node *> nodes;
    nodes.push(root_);
    while (!nodes.empty()) {
        auto *node = nodes.top();
        nodes.pop();
        if (node->left) {
            nodes.push(node->left);
        }
        if (node->right) {
            nodes.push(node->right);
        }
        delete node;
    }
    root_ = nullptr;
    count_ = 0;
}
std::size_t BST::size() const noexcept { return count_; }
} // namespace lr3
