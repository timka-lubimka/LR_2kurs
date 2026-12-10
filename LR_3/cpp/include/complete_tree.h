#pragma once
#include <cstddef>
#include <deque>
namespace lr3 {
class CompleteTree {
  public:
    CompleteTree() = default;
    ~CompleteTree();
    CompleteTree(const CompleteTree &) = delete;
    CompleteTree &operator=(const CompleteTree &) = delete;
    void insert(int value);
    bool contains(int value) const;
    bool is_complete() const;
    std::deque<int> level_order() const;
    std::size_t size() const noexcept;
    void clear() noexcept;

  private:
    struct Node {
        int value;
        Node *left = nullptr;
        Node *right = nullptr;
    };
    Node *node_at(std::size_t index) const;
    static void delete_nodes(Node *node) noexcept;
    Node *root_ = nullptr;
    std::size_t count_ = 0;
};
} 
