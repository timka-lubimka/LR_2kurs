#include "queue.h"

namespace lr3 {
std::size_t Queue::size() const noexcept { return list_.size(); }

bool Queue::empty() const noexcept { return list_.empty(); }

void Queue::enqueue(const std::string &value) { list_.push_back(value); }

bool Queue::dequeue(std::string &out) { return list_.pop_front(out); }

std::deque<std::string> Queue::values() const { return list_.values(); }

void Queue::clear() noexcept { list_.clear(); }
const std::string &Queue::front() const { return list_.front(); }
} // namespace lr3
