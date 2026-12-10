#include "array.h"
#include "bst.h"
#include "hash_table.h"
#include "singly_list.h"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
template <typename Fn> void bench(const char *title, int n, Fn fn) {
    auto start = std::chrono::steady_clock::now();
    fn();
    auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                       std::chrono::steady_clock::now() - start)
                       .count();
    std::cout << title << "," << n << "," << elapsed << "\n";
}
int main(int argc, char **argv) {
    const int n = argc > 1 ? std::atoi(argv[1]) : 10000;
    if (n < 1 || n > 1000000) {
        return 1;
    }
    std::cout << "operation,n,microseconds\n";
    bench("array_push", n, [&] {
        lr3::Array a;
        for (int i = 0; i < n; ++i) {
            a.push_back(std::to_string(i));
        }
    });
    bench("singly_push", n, [&] {
        lr3::SinglyList a;
        for (int i = 0; i < n; ++i) {
            a.push_back(std::to_string(i));
        }
    });
    bench("hash_linear_insert", n, [&] {
        lr3::HashTable h;
        for (int i = 0; i < n; ++i) {
            h.insert(std::to_string(i), "value");
        }
    });
    bench("hash_double_insert", n, [&] {
        lr3::HashTable h(lr3::HashTable::Probing::DoubleHashing);
        for (int i = 0; i < n; ++i) {
            h.insert(std::to_string(i), "value");
        }
    });
    bench("bst_insert", n, [&] {
        lr3::BST t;
        for (int i = 0; i < n; ++i) {
            t.insert(static_cast<int>((i * 7919LL) % 1000003));
        }
    });
}
