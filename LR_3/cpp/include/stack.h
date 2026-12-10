#pragma once
#include "singly_list.h"
namespace lr3 {
class Stack {
  public:
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void push(const std::string &value);
    bool pop(std::string &out);
    const std::string &top() const;
    std::deque<std::string> values() const;
    void clear() noexcept;

  private:
    SinglyList list_;
};
} // namespace lr3
