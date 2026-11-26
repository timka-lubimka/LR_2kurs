#include "myset.h"
#include <algorithm>

bool SETADD(MySet& set, const std::string& value) {
    return set.table.add(value);
}

bool SETDEL(MySet& set, const std::string& value) {
    return set.table.remove(value);
}

bool SET_AT(MySet& set, const std::string& value) {
    return set.table.contains(value);
}

void SetSave(const MySet& set, std::ostream& output) {
    Array items;
    for (int i = 0; i < set.table.keys.size; ++i) {
        if (set.table.states.data[i] == "used") {
            addArrayEnd(items, set.table.keys.data[i]);
        }
    }
    if (items.size > 1) {
        std::sort(items.data, items.data + items.size);
    }
    for (int i = 0; i < items.size; ++i) {
        output << items.data[i] << '\n';
    }
    delete[] items.data;
}
