#include "array.h"
#include <algorithm>
#include <stdexcept>
#include <utility>
namespace lr3 {
Array::~Array() { delete[] data_; }
void Array::grow() {
    const auto next = capacity_ == 0 ? 4 : capacity_ * 2;
    auto *replacement = new std::string[next];
    for (std::size_t i = 0; i < size_; ++i) {
        replacement[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = replacement;
    capacity_ = next;
}
void Array::push_back(std::string value) {
    if (size_ == capacity_) {
        grow();
    }
    data_[size_] = std::move(value);
    ++size_;
}
bool Array::insert(std::size_t i, std::string v) {
    if (i > size_) {
        return false;
    }
    if (size_ == capacity_) {
        grow();
    }
    for (auto j = size_; j > i; --j) {
        data_[j] = std::move(data_[j - 1]);
    }
    data_[i] = std::move(v);
    ++size_;
    return true;
}
bool Array::erase(std::size_t i) {
    if (i >= size_) {
        return false;
    }
    for (auto j = i; j + 1 < size_; ++j) {
        data_[j] = std::move(data_[j + 1]);
    }
    --size_;
    data_[size_].clear();
    return true;
}
bool Array::set(std::size_t i, const std::string &v) {
    if (i >= size_) {
        return false;
    }
    data_[i] = v;
    return true;
}
const std::string &Array::at(std::size_t i) const {
    if (i >= size_) {
        throw std::out_of_range("Array::at");
    }
    return data_[i];
}
bool Array::contains(const std::string &v) const {
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] == v) {
            return true;
        }
    }
    return false;
}
std::deque<std::string> Array::values() const {
    if (size_ == 0) {
        return {};
    }
    return {data_, data_ + size_};
}
std::size_t Array::size() const noexcept { return size_; }
bool Array::empty() const noexcept { return size_ == 0; }
void Array::clear() noexcept { size_ = 0; }
} // namespace lr3
