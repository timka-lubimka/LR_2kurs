#pragma once
#include "singly_list.h"
namespace lr3 {
class Queue {
  public:
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void enqueue(const std::string &value);
    bool dequeue(std::string &out);
    const std::string &front() const;
    std::deque<std::string> values() const;
    void clear() noexcept;

  private:
    SinglyList list_;
};
} // namespace lr3
