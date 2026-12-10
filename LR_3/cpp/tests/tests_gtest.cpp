// Optional Google Test suite; install Google Test before compiling this file.
#include "array.h"
#include "bst.h"
#include "hash_table.h"
#include "queue.h"
#include "singly_list.h"
#include "stack.h"
#include <gtest/gtest.h>
using namespace lr3;
TEST(Array, InsertAndErase) {
    Array a;
    a.push_back("19");
    ASSERT_TRUE(a.insert(0, "variant"));
    EXPECT_EQ(a.at(0), "variant");
    EXPECT_TRUE(a.erase(0));
    EXPECT_EQ(a.at(0), "19");
}
TEST(Singly, InsertAfter) {
    SinglyList l;
    l.push_back("a");
    EXPECT_TRUE(l.insert_after("a", "b"));
    EXPECT_EQ(l.values(), (std::deque<std::string>{"a", "b"}));
}
TEST(Stack, LastInFirstOut) {
    Stack s;
    s.push("1");
    s.push("2");
    std::string out;
    ASSERT_TRUE(s.pop(out));
    EXPECT_EQ(out, "2");
}
TEST(Queue, FirstInFirstOut) {
    Queue q;
    q.enqueue("1");
    q.enqueue("2");
    std::string out;
    ASSERT_TRUE(q.dequeue(out));
    EXPECT_EQ(out, "1");
}
TEST(Hash, BothCollisionStrategies) {
    for (auto mode : {HashTable::Probing::Linear, HashTable::Probing::DoubleHashing}) {
        HashTable h(mode);
        for (int i = 0; i < 50; ++i) {
            EXPECT_TRUE(h.insert(std::to_string(i)));
        }
        EXPECT_EQ(h.size(), 50u);
    }
}
TEST(BST, RightView) {
    BST t;
    for (int v : {8, 3, 10, 1, 6, 14, 4}) {
        t.insert(v);
    }
    EXPECT_EQ(t.right_view(), (std::deque<int>{8, 10, 14, 4}));
}
