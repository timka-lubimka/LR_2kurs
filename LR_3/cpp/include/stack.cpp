#include "stack.h"

namespace lr3 {
std::size_t Stack::size() const noexcept { return list_.size(); }

bool Stack::empty() const noexcept { return list_.empty(); }

void Stack::push(const std::string &value) { list_.push_front(value); }

bool Stack::pop(std::string &out) { return list_.pop_front(out); }

std::deque<std::string> Stack::values() const { return list_.values(); }

void Stack::clear() noexcept { list_.clear(); }
const std::string &Stack::top() const { return list_.front(); }
} // namespace lr3
