#include "hash_table.h"
#include <algorithm>
#include <utility>
namespace lr3 {
HashTable::HashTable(Probing mode) : HashTable(mode, initial_capacity) {}
HashTable::HashTable(Probing mode, std::size_t capacity)
    : capacity_(capacity), slots_(std::make_unique<Slot[]>(capacity)), probing_(mode) {}
std::uint64_t HashTable::hash(const std::string &s) {
    std::uint64_t h = 14695981039346656037ULL;
    for (unsigned char c : s) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    return h;
}
bool HashTable::prime(std::size_t n) {
    for (std::size_t d = 2; d <= n / d; ++d) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}
std::size_t HashTable::step(const std::string &s) const {
    return probing_ == Probing::Linear ? 1 : 1 + hash("secondary:" + s) % (capacity_ - 1);
}
std::size_t HashTable::locate(const std::string &key, bool &found) const {
    const auto base = hash(key) % capacity_, delta = step(key);
    std::size_t deleted = capacity_;
    for (std::size_t i = 0; i < capacity_; ++i) {
        auto idx = (base + i * delta) % capacity_;
        ++probes_;
        const auto &slot = slots_[idx];
        if (slot.state == State::Used) {
            if (slot.entry.key == key) {
                found = true;
                return idx;
            }
            ++collisions_;
        } else if (slot.state == State::Deleted) {
            if (deleted == capacity_) {
                deleted = idx;
            }
        } else {
            found = false;
            return deleted == capacity_ ? idx : deleted;
        }
    }
    found = false;
    return deleted;
}
void HashTable::rehash() {
    auto capacity = capacity_ * 2 + 1;
    while (!prime(capacity)) {
        ++capacity;
    }
    HashTable larger(probing_, capacity);
    for (std::size_t i = 0; i < capacity_; ++i) {
        const auto &slot = slots_[i];
        if (slot.state == State::Used) {
            larger.insert(slot.entry.key, slot.entry.value);
        }
    }
    slots_.swap(larger.slots_);
    capacity_ = capacity;
    probes_ += larger.probes_;
    collisions_ += larger.collisions_;
}
bool HashTable::insert(const std::string &key, const std::string &value) {
    bool found = false;
    auto index = locate(key, found);
    if (found) {
        return false;
    }
    if ((count_ + 1) * 10 >= capacity_ * 7) {
        rehash();
        index = locate(key, found);
    }
    slots_[index] = {{key, value}, State::Used};
    ++count_;
    return true;
}
bool HashTable::get(const std::string &key, std::string &value) const {
    bool found = false;
    const auto index = locate(key, found);
    if (found) {
        value = slots_[index].entry.value;
    }
    return found;
}
bool HashTable::update(const std::string &key, const std::string &value) {
    bool found = false;
    const auto index = locate(key, found);
    if (found) {
        slots_[index].entry.value = value;
    }
    return found;
}
bool HashTable::contains(const std::string &key) const {
    bool found = false;
    locate(key, found);
    return found;
}
bool HashTable::erase(const std::string &key) {
    bool found = false;
    auto i = locate(key, found);
    if (!found) {
        return false;
    }
    slots_[i] = {{}, State::Deleted};
    --count_;
    return true;
}
std::deque<std::string> HashTable::values() const {
    std::deque<std::string> keys;
    for (const auto &entry : entries()) {
        keys.push_back(entry.key);
    }
    return keys;
}
std::deque<HashTable::Entry> HashTable::entries() const {
    std::deque<Entry> result;
    for (std::size_t i = 0; i < capacity_; ++i) {
        if (slots_[i].state == State::Used) {
            result.push_back(slots_[i].entry);
        }
    }
    std::sort(result.begin(), result.end(),
              [](const Entry &left, const Entry &right) { return left.key < right.key; });
    return result;
}
void HashTable::clear() {
    slots_ = std::make_unique<Slot[]>(initial_capacity);
    capacity_ = initial_capacity;
    count_ = probes_ = collisions_ = 0;
}
std::size_t HashTable::size() const noexcept { return count_; }
bool HashTable::empty() const noexcept { return count_ == 0; }
HashTable::Probing HashTable::mode() const noexcept { return probing_; }
HashTable::Stats HashTable::stats() const noexcept { return {probes_, collisions_, capacity_}; }
} // namespace lr3
