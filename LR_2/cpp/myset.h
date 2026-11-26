#pragma once
#include "hash_table.h"
#include <ostream>
#include <string>

struct MySet {
    HashTable table;
};

bool SETADD(MySet& set, const std::string& value);
bool SETDEL(MySet& set, const std::string& value);
bool SET_AT(MySet& set, const std::string& value);
void SetSave(const MySet& set, std::ostream& output);
