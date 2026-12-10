#include "complete_tree.h"
#include <queue>
namespace lr3 {
CompleteTree::~CompleteTree() { clear(); }
CompleteTree::Node *CompleteTree::node_at(std::size_t index) const {
    if (index == 1) {
        return root_;
    }
    auto *parent = node_at(index / 2);
    return index % 2 == 0 ? parent->left : parent->right;
}
void CompleteTree::insert(int value) {
    auto *node = new Node{value};
    const auto index = count_ + 1;
    if (index == 1) {
        root_ = node;
    } else {
        auto *parent = node_at(index / 2);
        if (index % 2 == 0) {
            parent->left = node;
        } else {
            parent->right = node;
        }
    }
    ++count_;
}
bool CompleteTree::contains(int value) const {
    if (!root_) {
        return false;
    }
    std::queue<const Node *> pending;
    pending.push(root_);
    while (!pending.empty()) {
        auto *node = pending.front();
        pending.pop();
        if (node->value == value) {
            return true;
        }
        if (node->left) {
            pending.push(node->left);
        }
        if (node->right) {
            pending.push(node->right);
        }
    }
    return false;
}
bool CompleteTree::is_complete() const {
    if (!root_) {
        return true;
    }
    std::queue<const Node *> pending;
    pending.push(root_);
    bool missing = false;
    while (!pending.empty()) {
        auto *node = pending.front();
        pending.pop();
        for (auto *child : {node->left, node->right}) {
            if (child) {
                if (missing) {
                    return false;
                }
                pending.push(child);
            } else {
                missing = true;
            }
        }
    }
    return true;
}
std::deque<int> CompleteTree::level_order() const {
    std::deque<int> values;
    if (!root_) {
        return values;
    }
    std::queue<const Node *> pending;
    pending.push(root_);
    while (!pending.empty()) {
        auto *node = pending.front();
        pending.pop();
        values.push_back(node->value);
        if (node->left) {
            pending.push(node->left);
        }
        if (node->right) {
            pending.push(node->right);
        }
    }
    return values;
}
void CompleteTree::delete_nodes(Node *node) noexcept {
    if (node) {
        delete_nodes(node->left);
        delete_nodes(node->right);
        delete node;
    }
}
void CompleteTree::clear() noexcept {
    delete_nodes(root_);
    root_ = nullptr;
    count_ = 0;
}
std::size_t CompleteTree::size() const noexcept { return count_; }
} // namespace lr3
