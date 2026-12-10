
#include "array.h"
#include "complete_tree.h"
#include "doubly_list.h"
#include "hash_table.h"
#include <catch2/catch_test_macros.hpp>
using namespace lr3;
TEST_CASE("Array bounds", "[array]") {
    Array a;
    REQUIRE_FALSE(a.erase(0));
    REQUIRE_THROWS_AS(a.at(0), std::out_of_range);
    a.push_back("ok");
    REQUIRE(a.at(0) == "ok");
}
TEST_CASE("Doubly linked list reverse traversal", "[list]") {
    DoublyList l;
    l.push_back("a");
    l.push_back("b");
    REQUIRE((l.values(true) == std::deque<std::string>{"b", "a"}));
}
TEST_CASE("Complete tree remains complete", "[tree]") {
    CompleteTree t;
    for (int i = 0; i < 20; ++i) {
        t.insert(i);
    }
    REQUIRE(t.is_complete());
    REQUIRE(t.size() == 20);
}
TEST_CASE("Double hashing and deleted slot", "[hash]") {
    HashTable t(HashTable::Probing::DoubleHashing);
    REQUIRE(t.insert("key"));
    REQUIRE(t.erase("key"));
    REQUIRE(t.insert("key"));
}
