#pragma once
#include <cstddef>
#include <deque>
#include <string>
namespace lr3 {
class SinglyList {
  public:
    SinglyList() = default;
    ~SinglyList();
    SinglyList(const SinglyList &) = delete;
    SinglyList &operator=(const SinglyList &) = delete;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void push_front(std::string value);
    void push_back(std::string value);
    bool pop_front(std::string &output);
    bool pop_back(std::string &output);
    bool insert_before(const std::string &target, const std::string &value);
    bool insert_after(const std::string &target, const std::string &value);
    bool erase(const std::string &value);
    bool erase_before(const std::string &target);
    bool erase_after(const std::string &target);
    bool get(std::size_t index, std::string &out) const;
    bool contains(const std::string &value) const;
    const std::string &front() const;
    std::deque<std::string> values() const;
    void clear() noexcept;

  private:
    struct Node {
        std::string value;
        Node *next = nullptr;
    };
    Node *head_ = nullptr;
    Node *tail_ = nullptr;
    std::size_t size_ = 0;
    void unlink(Node *previous, Node *node);
};
} // namespace lr3
