#pragma once
#include <cstddef>
#include <cstdint>
#include <deque>
#include <memory>
#include <string>
namespace lr3 {
class HashTable {
  public:
    enum class Probing { Linear, DoubleHashing };
    struct Stats {
        std::size_t probes, collisions, capacity;
    };

    struct Entry {
        std::string key;
        std::string value;
    };

    explicit HashTable(Probing mode = Probing::Linear);
    HashTable(const HashTable &) = delete;
    HashTable &operator=(const HashTable &) = delete;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    Probing mode() const noexcept;
    bool insert(const std::string &key, const std::string &value = {});
    bool get(const std::string &key, std::string &value) const;
    bool update(const std::string &key, const std::string &value);
    bool contains(const std::string &key) const;
    bool erase(const std::string &key);
    std::deque<std::string> values() const;
    std::deque<Entry> entries() const;
    void clear();
    Stats stats() const noexcept;

  private:
    enum class State { Empty, Used, Deleted };
    struct Slot {
        Entry entry;
        State state = State::Empty;
    };
    static constexpr std::size_t initial_capacity = 17;
    std::size_t capacity_;
    std::unique_ptr<Slot[]> slots_;
    Probing probing_;
    std::size_t count_ = 0;
    mutable std::size_t probes_ = 0;
    mutable std::size_t collisions_ = 0;
    static std::uint64_t hash(const std::string &key);
    HashTable(Probing mode, std::size_t capacity);
    static bool prime(std::size_t number);
    std::size_t step(const std::string &key) const;
    std::size_t locate(const std::string &key, bool &found) const;
    void rehash();
};
} // namespace lr3
