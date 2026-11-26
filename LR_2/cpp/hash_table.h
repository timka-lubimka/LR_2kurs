#pragma once
#include "../LR-1/cpp/array.h"
#include <cstdint>
#include <cstddef>

struct HashTable {
    Array keys;
    Array values;
    Array states;
    size_t count = 0, probes = 0, collisions = 0;
    bool doubleHash;

    explicit HashTable(bool useDoubleHash = false, int capacity = 17);
    ~HashTable();
    static uint64_t hash(const std::string& key);
    size_t step(const std::string& key) const;
    size_t locate(const std::string& key, bool& found);
    static bool prime(int number);
    void rehash();
    bool add(const std::string& key);
    bool put(const std::string& key, const std::string& value);
    bool get(const std::string& key, std::string& value);
    bool contains(const std::string& key);
    bool remove(const std::string& key);

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
};
