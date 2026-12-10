#pragma once
#include <cstddef>
#include <deque>
#include <string>

namespace lr3 {
class Array {
  public:
    Array() = default;
    ~Array();
    Array(const Array &) = delete;
    Array &operator=(const Array &) = delete;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void push_back(std::string value);
    bool insert(std::size_t index, std::string value);
    bool erase(std::size_t index);
    bool set(std::size_t index, const std::string &value);
    const std::string &at(std::size_t index) const;
    bool contains(const std::string &value) const;
    std::deque<std::string> values() const;
    void clear() noexcept;

  private:
    std::string *data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
    void grow();
};
} // namespace lr3
