#pragma once
#include <cstddef>
#include <deque>
namespace lr3 {
class BST {
  public:
    BST() = default;
    ~BST();
    BST(const BST &) = delete;
    BST &operator=(const BST &) = delete;
    bool insert(int value);
    bool contains(int value) const;
    std::deque<int> in_order() const;
    std::deque<int> pre_order() const;
    std::deque<int> right_view() const;
    std::size_t size() const noexcept;
    void clear() noexcept;

  private:
    struct Node {
        int value;
        Node *left = nullptr;
        Node *right = nullptr;
    };
    Node *root_ = nullptr;
    std::size_t count_ = 0;
};
} // namespace lr3
