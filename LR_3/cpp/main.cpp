#include "serialization.h"
#include <exception>
#include <iostream>
#include <string>
namespace {
void show(const lr3::Snapshot &s) {
    std::cout << "LR-3 variant 19 | C++\n";
    std::cout << "Array:";
    for (auto &v : s.array.values()) {
        std::cout << ' ' << v;
    }
    std::cout << "\nStack (top first):";
    for (auto &v : s.stack.values()) {
        std::cout << ' ' << v;
    }
    std::cout << "\nSingly linked list:";
    for (const auto &value : s.singly.values()) {
        std::cout << ' ' << value;
    }
    std::cout << "\nDoubly linked list:";
    for (const auto &value : s.doubly.values()) {
        std::cout << ' ' << value;
    }
    std::cout << "\nQueue:";
    for (const auto &value : s.queue.values()) {
        std::cout << ' ' << value;
    }
    std::cout << "\nHash (linear):";
    for (const auto &entry : s.linear.entries()) {
        std::cout << ' ' << entry.key << '=' << entry.value;
    }
    std::cout << "\nHash (double):";
    for (const auto &entry : s.double_hash.entries()) {
        std::cout << ' ' << entry.key << '=' << entry.value;
    }
    std::cout << "\nComplete tree:";
    for (auto v : s.complete.level_order()) {
        std::cout << ' ' << v;
    }
    std::cout << "\nBST right view:";
    for (auto v : s.bst.right_view()) {
        std::cout << ' ' << v;
    }
    std::cout << '\n';
}
} // namespace
int main(int argc, char **argv) {
    try {
        lr3::Snapshot s;
        if (argc == 4 && std::string(argv[1]) == "load") {
            if (std::string(argv[2]) == "binary") {
                lr3::load_binary(s, argv[3]);
            } else if (std::string(argv[2]) == "text") {
                lr3::load_text(s, argv[3]);
            } else {
                throw std::invalid_argument("format must be binary or text");
            }
        } else {
            for (auto &v : {"19", "C++", "Go"}) {
                s.array.push_back(v);
            }
            s.singly.push_back("first");
            s.doubly.push_back("second");
            s.stack.push("A");
            s.stack.push("B");
            s.queue.enqueue("front");
            s.linear.insert("variant", "19");
            s.double_hash.insert("variant", "19");
            for (int x : {8, 3, 10, 1, 6, 14, 4}) {
                s.complete.insert(x);
                s.bst.insert(x);
            }
            if (argc == 4 && std::string(argv[1]) == "save") {
                if (std::string(argv[2]) == "binary") {
                    lr3::save_binary(s, argv[3]);
                } else if (std::string(argv[2]) == "text") {
                    lr3::save_text(s, argv[3]);
                } else {
                    throw std::invalid_argument("format must be binary or text");
                }
                std::cout << "Saved: " << argv[3] << '\n';
            } else if (argc != 1) {
                std::cerr << "Usage: lr3-cpp [save|load] [binary|text] filename\n";
                return 2;
            }
        }
        show(s);
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
