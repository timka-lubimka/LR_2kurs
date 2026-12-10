#pragma once
#include "array.h"
#include "bst.h"
#include "complete_tree.h"
#include "doubly_list.h"
#include "hash_table.h"
#include "queue.h"
#include "singly_list.h"
#include "stack.h"
#include <string>
namespace lr3 {
struct Snapshot {
    Array array;
    SinglyList singly;
    DoublyList doubly;
    Stack stack;
    Queue queue;
    HashTable linear;
    HashTable double_hash{HashTable::Probing::DoubleHashing};
    CompleteTree complete;
    BST bst;
    void clear();
};
void save_binary(const Snapshot &state, const std::string &filename);
void load_binary(Snapshot &state, const std::string &filename);
void save_text(const Snapshot &state, const std::string &filename);
void load_text(Snapshot &state, const std::string &filename);
} // namespace lr3
