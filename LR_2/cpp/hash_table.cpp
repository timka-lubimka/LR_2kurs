#include "hash_table.h"
#include <utility>

HashTable::HashTable(bool useDoubleHash, int capacity)
    : doubleHash(useDoubleHash) {
    while (!prime(capacity)) {
        ++capacity;
    }
    for (int i = 0; i < capacity; ++i) {
        addArrayEnd(keys, "");
        addArrayEnd(values, "");
        addArrayEnd(states, "empty");
    }
}

HashTable::~HashTable() {
    delete[] keys.data;
    delete[] values.data;
    delete[] states.data;
}

uint64_t HashTable::hash(const std::string& key) {
    // Для числовых ключей используем свёртку блоков по три цифры.
    if (!key.empty() && key.find_first_not_of("0123456789") == std::string::npos) {
        uint64_t sum = 0;
        for (size_t i = 0; i < key.size(); i += 3) sum += std::stoull(key.substr(i, 3));
        return sum;
    }
    uint64_t hashValue = 14695981039346656037ULL;
    for (unsigned char c : key) {
        hashValue ^= c;
        hashValue *= 1099511628211ULL;
    }
    return hashValue;
}

size_t HashTable::step(const std::string& key) const {
    if (!doubleHash) {
        return 1;
    }
    return 1 + hash("secondary:" + key) % (keys.size - 1);
}

size_t HashTable::locate(const std::string& key, bool& found) {
    size_t size = keys.size;
    size_t start = hash(key) % size;
    size_t probeStep = step(key);
    size_t firstDeleted = size;
    for (size_t i = 0; i < size; ++i) {
        size_t index = (start + i * probeStep) % size;
        ++probes;
        if (states.data[index] == "used") {
            if (keys.data[index] == key) {
                found = true;
                return index;
            }
            ++collisions;
        } else if (states.data[index] == "deleted") {
            // Удалённая ячейка не прерывает цепочку поиска.
            if (firstDeleted == size) {
                firstDeleted = index;
            }
        } else {
            found = false;
            return firstDeleted == size ? index : firstDeleted;
        }
    }
    found = false;
    return firstDeleted;
}

bool HashTable::prime(int number) {
    if (number < 2) {
        return false;
    }
    for (int divisor = 2; divisor <= number / divisor; ++divisor) {
        if (number % divisor == 0) {
            return false;
        }
    }
    return true;
}

void HashTable::rehash() {
    HashTable old(doubleHash, keys.size * 2 + 1);
    // Новые массивы переходят в таблицу, старые — во временный объект.
    std::swap(keys, old.keys);
    std::swap(values, old.values);
    std::swap(states, old.states);
    count = 0;
    for (int i = 0; i < old.keys.size; ++i) {
        if (old.states.data[i] == "used") {
            put(old.keys.data[i], old.values.data[i]);
        }
    }
}

bool HashTable::add(const std::string& key) {
    if (contains(key)) return false;
    return put(key, "true");
}

bool HashTable::get(const std::string& key, std::string& value) {
    bool found = false;
    size_t index = locate(key, found);
    if (found) value = values.data[index];
    return found;
}

bool HashTable::put(const std::string& key, const std::string& value) {
    if ((count + 1) * 10 >= static_cast<size_t>(keys.size) * 7) {
        rehash();
    }
    bool found = false;
    size_t index = locate(key, found);
    if (found) {
        replaceArrayAt(values, index, value);
        return false;
    }
    if (index == static_cast<size_t>(keys.size)) {
        rehash();
        return put(key, value);
    }
    replaceArrayAt(keys, index, key);
    replaceArrayAt(values, index, value);
    replaceArrayAt(states, index, "used");
    ++count;
    return true;
}

bool HashTable::contains(const std::string& key) {
    bool found = false;
    locate(key, found);
    return found;
}

bool HashTable::remove(const std::string& key) {
    bool found = false;
    size_t index = locate(key, found);
    if (!found) {
        return false;
    }
    replaceArrayAt(keys, index, "");
    replaceArrayAt(values, index, "");
    replaceArrayAt(states, index, "deleted");
    --count;
    return true;
}
