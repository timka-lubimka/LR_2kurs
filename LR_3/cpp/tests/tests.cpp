#define BOOST_TEST_MODULE LR3_variant19
#include "array.h"
#include "bst.h"
#include "complete_tree.h"
#include "doubly_list.h"
#include "hash_table.h"
#include "queue.h"
#include "singly_list.h"
#include "stack.h"
#include <boost/test/unit_test.hpp>
#include <deque>
#include <string>
using namespace lr3;
BOOST_AUTO_TEST_CASE(array_empty_and_bounds) {
    Array a;
    BOOST_TEST(a.empty());
    BOOST_TEST(a.size() == 0u);
    BOOST_TEST(!a.erase(0));
    BOOST_TEST(!a.set(0, "x"));
    BOOST_TEST(!a.insert(1, "a"));
    BOOST_CHECK_THROW(a.at(0), std::out_of_range);
    BOOST_TEST(!a.contains("a"));
    BOOST_TEST(a.values().empty());
}
BOOST_AUTO_TEST_CASE(array_operations_and_growth) {
    Array a;
    for (int i = 0; i < 40; ++i) {
        a.push_back(std::to_string(i));
    }
    BOOST_TEST(a.size() == 40u);
    BOOST_TEST(a.at(2) == "2");
    BOOST_TEST(a.contains("10"));
    BOOST_TEST(a.insert(0, "first"));
    BOOST_TEST(a.insert(41, "last"));
    BOOST_TEST(a.insert(3, "inside"));
    BOOST_TEST(a.at(0) == "first");
    BOOST_TEST(a.at(3) == "inside");
    BOOST_TEST(a.at(42) == "last");
    BOOST_TEST(a.set(3, "changed"));
    BOOST_TEST(a.at(3) == "changed");
    BOOST_TEST(a.erase(0));
    BOOST_TEST(a.erase(a.size() - 1));
    BOOST_TEST(a.erase(1));
    BOOST_TEST(a.size() == 40u);
    a.clear();
    BOOST_TEST(a.empty());
    BOOST_TEST(a.values().empty());
}
BOOST_AUTO_TEST_CASE(singly_empty_and_single) {
    SinglyList l;
    std::string x;
    BOOST_TEST(l.empty());
    BOOST_TEST(!l.pop_front(x));
    BOOST_TEST(!l.erase("x"));
    BOOST_TEST(!l.insert_after("x", "y"));
    BOOST_TEST(!l.contains("x"));
    BOOST_CHECK_THROW(l.front(), std::out_of_range);
    l.push_front("only");
    BOOST_TEST(l.front() == "only");
    BOOST_TEST(l.pop_front(x));
    BOOST_TEST(x == "only");
    BOOST_TEST(l.empty());
    l.push_back("tail");
    BOOST_TEST(l.erase("tail"));
    BOOST_TEST(l.empty());
}
BOOST_AUTO_TEST_CASE(singly_chain_operations) {
    SinglyList l;
    l.push_back("a");
    l.push_back("b");
    l.push_front("start");
    BOOST_TEST(l.insert_after("b", "end"));
    BOOST_TEST(l.insert_after("start", "middle"));
    BOOST_TEST(l.values() == (std::deque<std::string>{"start", "middle", "a", "b", "end"}),
               boost::test_tools::per_element());
    BOOST_TEST(l.erase("middle"));
    BOOST_TEST(l.erase("end"));
    BOOST_TEST(l.erase("start"));
    BOOST_TEST(l.size() == 2u);
    BOOST_TEST(!l.erase("missing"));
    BOOST_TEST(l.contains("a"));
    l.clear();
    BOOST_TEST(l.empty());
    l.push_back("fresh");
    BOOST_TEST(l.front() == "fresh");
}
BOOST_AUTO_TEST_CASE(doubly_empty_single_and_reverse) {
    DoublyList l;
    std::string out;
    BOOST_TEST(l.empty());
    BOOST_TEST(!l.pop_back(out));
    BOOST_TEST(!l.erase("x"));
    BOOST_TEST(!l.insert_before("no", "x"));
    BOOST_TEST(!l.insert_after("no", "x"));
    l.push_front("one");
    BOOST_TEST(l.contains("one"));
    BOOST_TEST(l.pop_back(out));
    BOOST_TEST(out == "one");
    BOOST_TEST(l.empty());
    l.push_back("only");
    BOOST_TEST(l.erase("only"));
    BOOST_TEST(l.empty());
}
BOOST_AUTO_TEST_CASE(doubly_links) {
    DoublyList l;
    l.push_back("B");
    l.push_front("A");
    l.push_back("D");
    BOOST_TEST(l.insert_after("B", "C"));
    BOOST_TEST(l.insert_before("A", "0"));
    BOOST_TEST(l.insert_before("D", "X"));
    BOOST_TEST(l.insert_after("D", "E"));
    BOOST_TEST(l.values() == (std::deque<std::string>{"0", "A", "B", "C", "X", "D", "E"}),
               boost::test_tools::per_element());
    BOOST_TEST(l.values(true) == (std::deque<std::string>{"E", "D", "X", "C", "B", "A", "0"}),
               boost::test_tools::per_element());
    BOOST_TEST(l.erase("0"));
    BOOST_TEST(l.erase("E"));
    BOOST_TEST(l.erase("C"));
    BOOST_TEST(!l.contains("no"));
    BOOST_TEST(l.size() == 4u);
    l.clear();
    BOOST_TEST(l.values().empty());
}
BOOST_AUTO_TEST_CASE(stack_lifo) {
    Stack s;
    std::string v;
    BOOST_TEST(s.empty());
    BOOST_TEST(!s.pop(v));
    BOOST_CHECK_THROW(s.top(), std::out_of_range);
    s.push("first");
    s.push("second");
    BOOST_TEST(s.size() == 2u);
    BOOST_TEST(s.top() == "second");
    BOOST_TEST(s.values() == (std::deque<std::string>{"second", "first"}),
               boost::test_tools::per_element());
    BOOST_TEST(s.pop(v));
    BOOST_TEST(v == "second");
    BOOST_TEST(s.pop(v));
    BOOST_TEST(v == "first");
    s.push("x");
    s.clear();
    BOOST_TEST(s.empty());
}
BOOST_AUTO_TEST_CASE(queue_fifo) {
    Queue q;
    std::string v;
    BOOST_TEST(q.empty());
    BOOST_TEST(!q.dequeue(v));
    BOOST_CHECK_THROW(q.front(), std::out_of_range);
    q.enqueue("first");
    q.enqueue("second");
    BOOST_TEST(q.size() == 2u);
    BOOST_TEST(q.front() == "first");
    BOOST_TEST(q.values() == (std::deque<std::string>{"first", "second"}),
               boost::test_tools::per_element());
    BOOST_TEST(q.dequeue(v));
    BOOST_TEST(v == "first");
    q.enqueue("third");
    BOOST_TEST(q.dequeue(v));
    BOOST_TEST(v == "second");
    BOOST_TEST(q.dequeue(v));
    BOOST_TEST(v == "third");
    q.clear();
    BOOST_TEST(q.empty());
}
BOOST_AUTO_TEST_CASE(hash_linear_duplicate_erase_reinsert) {
    HashTable h;
    BOOST_TEST(h.empty());
    BOOST_TEST(static_cast<int>(h.mode()) == static_cast<int>(HashTable::Probing::Linear));
    BOOST_TEST(!h.contains("abc"));
    BOOST_TEST(!h.erase("abc"));
    BOOST_TEST(h.insert("abc"));
    BOOST_TEST(!h.insert("abc"));
    BOOST_TEST(h.insert(""));
    BOOST_TEST(h.contains("abc"));
    BOOST_TEST(h.size() == 2u);
    BOOST_TEST(h.erase("abc"));
    BOOST_TEST(!h.contains("abc"));
    BOOST_TEST(h.insert("abc"));
    BOOST_TEST(h.values() == (std::deque<std::string>{"", "abc"}),
               boost::test_tools::per_element());
    BOOST_TEST(h.stats().capacity >= 17u);
    BOOST_TEST(h.stats().probes > 0u);
    h.clear();
    BOOST_TEST(h.size() == 0u);
}
BOOST_AUTO_TEST_CASE(hash_double_collisions_and_rehash) {
    HashTable h(HashTable::Probing::DoubleHashing);
    BOOST_TEST(static_cast<int>(h.mode()) == static_cast<int>(HashTable::Probing::DoubleHashing));
    for (int i = 0; i < 250; ++i) {
        BOOST_TEST(h.insert("key" + std::to_string(i)));
    }
    BOOST_TEST(h.size() == 250u);
    BOOST_TEST(h.stats().capacity > 17u);
    for (int i = 0; i < 250; ++i) {
        BOOST_TEST(h.contains("key" + std::to_string(i)));
    }
    for (int i = 0; i < 250; i += 2) {
        BOOST_TEST(h.erase("key" + std::to_string(i)));
    }
    for (int i = 0; i < 250; i += 2) {
        BOOST_TEST(!h.contains("key" + std::to_string(i)));
    }
    for (int i = 0; i < 250; i += 2) {
        BOOST_TEST(h.insert("key" + std::to_string(i)));
    }
    BOOST_TEST(h.size() == 250u);
    BOOST_TEST(!h.erase("unknown"));
}
BOOST_AUTO_TEST_CASE(complete_tree_empty_and_levels) {
    CompleteTree t;
    BOOST_TEST(t.size() == 0u);
    BOOST_TEST(t.is_complete());
    BOOST_TEST(!t.contains(3));
    BOOST_TEST(t.level_order().empty());
    for (int x : {8, 3, 10, 1, 6, 14, 4}) {
        t.insert(x);
    }
    BOOST_TEST(t.level_order() == (std::deque<int>{8, 3, 10, 1, 6, 14, 4}),
               boost::test_tools::per_element());
    BOOST_TEST(t.is_complete());
    BOOST_TEST(t.contains(14));
    BOOST_TEST(!t.contains(99));
    BOOST_TEST(t.size() == 7u);
    t.clear();
    BOOST_TEST(t.is_complete());
    BOOST_TEST(t.level_order().empty());
    t.insert(1);
    BOOST_TEST(t.contains(1));
}
BOOST_AUTO_TEST_CASE(bst_insert_inorder_view) {
    BST t;
    BOOST_TEST(t.size() == 0u);
    BOOST_TEST(!t.contains(1));
    BOOST_TEST(t.right_view().empty());
    BOOST_TEST(t.pre_order().empty());
    BOOST_TEST(t.insert(8));
    BOOST_TEST(!t.insert(8));
    for (int v : {3, 10, 1, 6, 14, 4}) {
        BOOST_TEST(t.insert(v));
    }
    BOOST_TEST(t.contains(6));
    BOOST_TEST(!t.contains(-9));
    BOOST_TEST(t.size() == 7u);
    BOOST_TEST(t.in_order() == (std::deque<int>{1, 3, 4, 6, 8, 10, 14}),
               boost::test_tools::per_element());
    BOOST_TEST(t.pre_order() == (std::deque<int>{8, 3, 1, 6, 4, 10, 14}),
               boost::test_tools::per_element());
    BOOST_TEST(t.right_view() == (std::deque<int>{8, 10, 14, 4}), boost::test_tools::per_element());
    t.clear();
    BOOST_TEST(t.size() == 0u);
    BOOST_TEST(t.in_order().empty());
    t.insert(99);
    BOOST_TEST(t.right_view().at(0) == 99);
}
BOOST_AUTO_TEST_CASE(array_insert_grows_from_empty_and_full_capacity) {
    Array values;
    BOOST_TEST(values.insert(0, "first"));
    for (int i = 0; i < 80; ++i) {
        BOOST_TEST(values.insert(values.size() / 2, std::to_string(i)));
    }
    BOOST_TEST(values.size() == 81u);
    BOOST_TEST(values.contains("first"));
    SinglyList list;
    list.push_back("present");
    BOOST_TEST(!list.contains("missing"));
}
BOOST_AUTO_TEST_CASE(hash_search_with_no_empty_slots_and_many_tombstones) {
    for (auto mode : {HashTable::Probing::Linear, HashTable::Probing::DoubleHashing}) {
        HashTable table(mode);
        // Repeated insert/erase visits every bucket without increasing occupancy.
        for (int i = 0; i < 400; ++i) {
            const std::string key = "temporary-" + std::to_string(i);
            BOOST_TEST(table.insert(key));
            BOOST_TEST(table.erase(key));
        }
        BOOST_TEST(table.empty());
        BOOST_TEST(!table.contains("absent"));
        BOOST_TEST(table.insert("reused"));
        BOOST_TEST(!table.insert("reused"));
        BOOST_TEST(table.contains("reused"));
    }
}

BOOST_AUTO_TEST_CASE(hash_keeps_values_after_resize_and_removal) {
    for (auto mode : {HashTable::Probing::Linear, HashTable::Probing::DoubleHashing}) {
        HashTable table(mode);
        std::string value;
        BOOST_TEST(!table.get("missing", value));
        BOOST_TEST(!table.update("missing", "value"));
        for (int i = 0; i < 80; ++i) {
            BOOST_REQUIRE(table.insert(std::to_string(i), std::to_string(i * 2)));
        }
        BOOST_TEST(!table.insert("3", "duplicate"));
        BOOST_REQUIRE(table.get("3", value));
        BOOST_TEST(value == "6");
        BOOST_REQUIRE(table.update("3", "updated"));
        BOOST_REQUIRE(table.get("3", value));
        BOOST_TEST(value == "updated");
        BOOST_REQUIRE(table.erase("3"));
        BOOST_TEST(!table.get("3", value));
        BOOST_REQUIRE(table.insert("3", ""));
        BOOST_REQUIRE(table.get("3", value));
        BOOST_TEST(value.empty());
    }
}

template <typename List> void check_list_operations(List &list) {
    std::string value = "unchanged";
    BOOST_CHECK(!list.pop_front(value));
    BOOST_CHECK(!list.pop_back(value));
    BOOST_CHECK(!list.get(0, value));
    BOOST_CHECK_EQUAL(value, "unchanged");
    BOOST_CHECK(!list.insert_before("missing", "X"));
    BOOST_CHECK(!list.erase_before("missing"));
    BOOST_CHECK(!list.erase_after("missing"));

    list.push_back("B");
    BOOST_REQUIRE(list.insert_before("B", "A"));
    list.push_back("D");
    BOOST_REQUIRE(list.insert_before("D", "C"));
    BOOST_CHECK(!list.insert_before("missing", "X"));
    BOOST_REQUIRE(list.get(2, value));
    BOOST_CHECK_EQUAL(value, "C");
    BOOST_CHECK(!list.get(4, value));
    BOOST_CHECK_EQUAL(value, "C");
    BOOST_CHECK(!list.erase_before("A"));
    BOOST_CHECK(!list.erase_after("D"));
    BOOST_REQUIRE(list.erase_before("D"));
    BOOST_REQUIRE(list.erase_after("A"));
    BOOST_CHECK(list.values() == (std::deque<std::string>{"A", "D"}));
    BOOST_REQUIRE(list.pop_back(value));
    BOOST_CHECK_EQUAL(value, "D");
    BOOST_REQUIRE(list.pop_front(value));
    BOOST_CHECK_EQUAL(value, "A");
    BOOST_CHECK(list.empty());

    list.push_back("single");
    BOOST_REQUIRE(list.pop_back(value));
    BOOST_CHECK_EQUAL(value, "single");
    list.push_back("same");
    list.push_back("same");
    BOOST_REQUIRE(list.erase_before("same"));
    BOOST_REQUIRE(list.erase("same"));
    list.push_back("A");
    list.push_back("B");
    BOOST_REQUIRE(list.erase_after("A"));
    list.push_back("C");
    BOOST_REQUIRE(list.erase_before("C"));
    BOOST_REQUIRE(list.get(0, value));
    BOOST_CHECK_EQUAL(value, "C");
    BOOST_CHECK_EQUAL(list.size(), 1u);
}

BOOST_AUTO_TEST_CASE(singly_list_operations_from_lr1) {
    SinglyList list;
    check_list_operations(list);
}

BOOST_AUTO_TEST_CASE(doubly_list_operations_from_lr1) {
    DoublyList list;
    check_list_operations(list);
    list.push_back("D");
    list.push_back("E");
    BOOST_REQUIRE(list.erase_before("E"));
    BOOST_CHECK(list.values(true) == (std::deque<std::string>{"E", "C"}));
}
