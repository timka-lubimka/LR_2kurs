#include "serialization.h"
#include <boost/test/unit_test.hpp>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>

using namespace lr3;

namespace {
void populate(Snapshot &s) {
    for (auto &x : {"alpha", "a b", "\"quotes\"", "", "line\nbreak", "tab\tvalue", "back\\slash"}) {
        s.array.push_back(x);
        s.singly.push_back(x);
        s.doubly.push_back(x);
        s.queue.enqueue(x);
    }
    s.stack.push("first");
    s.stack.push("last");
    s.linear.insert("key", "linear value");
    s.linear.insert("another", "");
    s.double_hash.insert("key", "double\nvalue");
    s.double_hash.insert("different", "value\twith spaces");
    for (int v : {8, 3, 10, 1, 6, 14, 4}) {
        s.complete.insert(v);
        s.bst.insert(v);
    }
}
void same(const Snapshot &a, const Snapshot &b) {
    BOOST_TEST(a.array.values() == b.array.values(), boost::test_tools::per_element());
    BOOST_TEST(a.singly.values() == b.singly.values(), boost::test_tools::per_element());
    BOOST_TEST(a.doubly.values() == b.doubly.values(), boost::test_tools::per_element());
    BOOST_TEST(a.stack.values() == b.stack.values(), boost::test_tools::per_element());
    BOOST_TEST(a.queue.values() == b.queue.values(), boost::test_tools::per_element());
    for (auto tables :
         {std::make_pair(&a.linear, &b.linear), std::make_pair(&a.double_hash, &b.double_hash)}) {
        BOOST_TEST(tables.first->size() == tables.second->size());
        for (const auto &entry : tables.first->entries()) {
            std::string value;
            BOOST_REQUIRE(tables.second->get(entry.key, value));
            BOOST_TEST(value == entry.value);
        }
    }
    BOOST_TEST(a.complete.level_order() == b.complete.level_order(),
               boost::test_tools::per_element());
    BOOST_TEST(a.bst.pre_order() == b.bst.pre_order(), boost::test_tools::per_element());
    BOOST_TEST(a.bst.right_view() == b.bst.right_view(), boost::test_tools::per_element());
}
BOOST_AUTO_TEST_CASE(binary_roundtrip) {
    Snapshot source;
    populate(source);
    const std::string path = "bin/test_cpp.bin";
    save_binary(source, path);
    Snapshot loaded;
    loaded.array.push_back("old");
    load_binary(loaded, path);
    same(source, loaded);
    std::remove(path.c_str());
}
BOOST_AUTO_TEST_CASE(text_roundtrip) {
    Snapshot source;
    populate(source);
    const std::string path = "bin/test_cpp.txt";
    save_text(source, path);
    Snapshot loaded;
    load_text(loaded, path);
    same(source, loaded);
    std::remove(path.c_str());
}
BOOST_AUTO_TEST_CASE(empty_roundtrip) {
    Snapshot a, b;
    save_binary(a, "bin/empty.bin");
    load_binary(b, "bin/empty.bin");
    same(a, b);
    save_text(a, "bin/empty.txt");
    load_text(b, "bin/empty.txt");
    same(a, b);
    std::remove("bin/empty.bin");
    std::remove("bin/empty.txt");
}
BOOST_AUTO_TEST_CASE(corrupt_binary_and_text) {
    Snapshot s;
    BOOST_CHECK_THROW(load_binary(s, "does_not_exist.bin"), std::runtime_error);
    BOOST_CHECK_THROW(load_text(s, "does_not_exist.txt"), std::runtime_error);
    {
        std::ofstream o("bin/bad.bin", std::ios::binary);
        o << "wrong";
    }
    BOOST_CHECK_THROW(load_binary(s, "bin/bad.bin"), std::runtime_error);
    {
        std::ofstream o("bin/bad.bin", std::ios::binary);
        o << "LR3B\1\0\0\0";
    }
    BOOST_CHECK_THROW(load_binary(s, "bin/bad.bin"), std::runtime_error);
    {
        std::ofstream o("bin/bad.txt");
        o << "invalid 1\n";
    }
    BOOST_CHECK_THROW(load_text(s, "bin/bad.txt"), std::runtime_error);
    {
        std::ofstream o("bin/bad.txt");
        o << "LR3T 1\nnotanumber\n";
    }
    BOOST_CHECK_THROW(load_text(s, "bin/bad.txt"), std::runtime_error);
    {
        std::ofstream o("bin/bad.txt");
        o << "LR3T 1\n1\nnotquoted\n";
    }
    BOOST_CHECK_THROW(load_text(s, "bin/bad.txt"), std::runtime_error);
    {
        std::ofstream o("bin/bad.bin", std::ios::binary);
        o.write("LR3B", 4);
        for (auto b : {1, 0, 0, 0, 255, 255, 255, 255}) {
            o.put(static_cast<char>(b));
        }
    }
    BOOST_CHECK_THROW(load_binary(s, "bin/bad.bin"), std::runtime_error);
    std::remove("bin/bad.bin");
    std::remove("bin/bad.txt");
}

// Invalid files exercise separate parser branches and must preserve the old state.
void check_invalid_snapshot(const std::string &data, bool binary) {
    const std::string path = "bin/invalid_snapshot.dat";
    {
        std::ofstream file(path, std::ios::binary);
        file.write(data.data(), static_cast<std::streamsize>(data.size()));
    }
    Snapshot original, loaded;
    populate(original);
    populate(loaded);
    if (binary) {
        BOOST_CHECK_THROW(load_binary(loaded, path), std::runtime_error);
    } else {
        BOOST_CHECK_THROW(load_text(loaded, path), std::runtime_error);
    }
    same(original, loaded);
    std::remove(path.c_str());
}
std::string encoded_u32(std::uint32_t value) {
    std::string bytes;
    for (int shift = 0; shift < 32; shift += 8) {
        bytes.push_back(static_cast<char>((value >> shift) & 255));
    }
    return bytes;
}
BOOST_AUTO_TEST_CASE(binary_parser_limits_and_truncation) {
    const std::string header = "LR3B" + encoded_u32(1);
    check_invalid_snapshot("", true);
    check_invalid_snapshot("LR3B", true);
    check_invalid_snapshot("LR3B" + encoded_u32(3), true);
    check_invalid_snapshot(header + encoded_u32(1) + encoded_u32(1048577), true);
    check_invalid_snapshot(header + encoded_u32(1) + encoded_u32(4) + "ab", true);
    // Seven empty string groups precede the two integer groups.
    const std::string empty_groups(28, '\0');
    check_invalid_snapshot(header + empty_groups + encoded_u32(1000001), true);
    check_invalid_snapshot(header + empty_groups + encoded_u32(1) + "ab", true);
}
BOOST_AUTO_TEST_CASE(text_parser_versions_limits_and_truncation) {
    for (const std::string &data :
         {"", "LR3T", "LR3T 0\n", "LR3T 4\n", "LR3T 2\n1000001\n", "LR3T 1\n1\n\"unfinished",
          "LR3T 2\n1\nnot-a-length\n", "LR3T 2\n1\n1048577\n", "LR3T 2\n1\n3 x", "LR3T 2\n1\n4\nab",
          "LR3T 2\n1\n2\nab!", "LR3T 2\n0\n0\n0\n0\n0\n0\n0\nwrong\n",
          "LR3T 2\n0\n0\n0\n0\n0\n0\n0\n1000001\n",
          "LR3T 2\n0\n0\n0\n0\n0\n0\n0\n1\nnot-an-integer\n"}) {
        check_invalid_snapshot(data, false);
    }
    check_invalid_snapshot("LR3T 1\n1\n\"" + std::string(1048577, 'x') + "\"\n", false);
}
BOOST_AUTO_TEST_CASE(legacy_text_loads_and_replaces_existing_data) {
    const std::string path = "bin/legacy_snapshot.txt";
    {
        std::ofstream file(path, std::ios::binary);
        file << "LR3T 1\n1\n\"old value\"\n0\n0\n0\n0\n1\n\"legacy key\"\n0\n0\n0\n";
    }
    Snapshot loaded;
    populate(loaded);
    load_text(loaded, path);
    BOOST_TEST(loaded.array.values() == std::deque<std::string>{"old value"},
               boost::test_tools::per_element());
    std::string value = "old";
    BOOST_REQUIRE(loaded.linear.get("legacy key", value));
    BOOST_TEST(value.empty());
    BOOST_TEST(loaded.queue.empty());
    BOOST_TEST(loaded.bst.size() == 0u);
    std::remove(path.c_str());
}
BOOST_AUTO_TEST_CASE(serialization_rejects_invalid_output_and_oversized_strings) {
    Snapshot state;
    BOOST_CHECK_THROW(save_binary(state, "bin/no-such-directory/file.bin"), std::runtime_error);
    BOOST_CHECK_THROW(save_text(state, "bin/no-such-directory/file.txt"), std::runtime_error);
    state.array.push_back(std::string(1048577, 'x'));
    const std::string path = "bin/oversized_snapshot.dat";
    BOOST_CHECK_THROW(save_binary(state, path), std::runtime_error);
    BOOST_CHECK_THROW(save_text(state, path), std::runtime_error);
    std::remove(path.c_str());
}
BOOST_AUTO_TEST_CASE(serialization_rejects_hash_keys_without_values) {
    const std::string empty_lists(20, '\0');
    const auto one_key = encoded_u32(1) + encoded_u32(1) + "k";
    const std::string empty_group(4, '\0');
    check_invalid_snapshot("LR3B" + encoded_u32(2) + empty_lists + one_key + empty_group +
                               empty_group + empty_group,
                           true);
    check_invalid_snapshot("LR3T 3\n0\n0\n0\n0\n0\n0\n1\n1\nk\n0\n0\n", false);
}
} // namespace
