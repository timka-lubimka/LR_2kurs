#include "serialization.h"
#include <algorithm>
#include <cstdint>
#include <deque>
#include <fstream>
#include <iomanip>
#include <limits>
#include <stdexcept>
namespace lr3 {
namespace {
constexpr std::uint32_t max_items = 1000000;
constexpr std::uint32_t max_string = 1024 * 1024;
void write_u32(std::ostream &o, std::uint32_t n) {
    for (int i = 0; i < 4; ++i) {
        o.put(static_cast<char>((n >> (i * 8)) & 0xff));
    }
    if (!o) {
        throw std::runtime_error("write failed");
    }
}
std::uint32_t read_u32(std::istream &in) {
    std::uint32_t n = 0;
    for (int i = 0; i < 4; ++i) {
        auto c = in.get();
        if (c == std::char_traits<char>::eof()) {
            throw std::runtime_error("truncated file");
        }
        n |= static_cast<std::uint32_t>(static_cast<unsigned char>(c)) << (8 * i);
    }
    return n;
}
void write_strings(std::ostream &o, const std::deque<std::string> &v) {
    if (v.size() > max_items) {
        throw std::runtime_error("too many values");
    }
    write_u32(o, static_cast<std::uint32_t>(v.size()));
    for (const auto &s : v) {
        if (s.size() > max_string) {
            throw std::runtime_error("string too long");
        }
        write_u32(o, static_cast<std::uint32_t>(s.size()));
        o.write(s.data(), static_cast<std::streamsize>(s.size()));
        if (!o) {
            throw std::runtime_error("write failed");
        }
    }
}
std::deque<std::string> read_strings(std::istream &in) {
    const auto count = read_u32(in);
    if (count > max_items) {
        throw std::runtime_error("too many values");
    }
    std::deque<std::string> a;
    for (std::uint32_t i = 0; i < count; ++i) {
        auto len = read_u32(in);
        if (len > max_string) {
            throw std::runtime_error("string too long");
        }
        std::string s(len, '\0');
        in.read(s.data(), static_cast<std::streamsize>(len));
        if (!in) {
            throw std::runtime_error("truncated value");
        }
        a.push_back(std::move(s));
    }
    return a;
}
void write_ints(std::ostream &out, const std::deque<int> &a) {
    write_u32(out, static_cast<std::uint32_t>(a.size()));
    for (int n : a) {
        write_u32(out, static_cast<std::uint32_t>(static_cast<std::int32_t>(n)));
    }
}
std::deque<int> read_ints(std::istream &in) {
    auto n = read_u32(in);
    if (n > max_items) {
        throw std::runtime_error("too many values");
    }
    std::deque<int> out;
    for (std::uint32_t i = 0; i < n; ++i) {
        out.push_back(static_cast<std::int32_t>(read_u32(in)));
    }
    return out;
}

void write_text_strings(std::ostream &out, const std::deque<std::string> &values) {
    if (values.size() > max_items) {
        throw std::runtime_error("too many values");
    }
    out << values.size() << '\n';
    for (const auto &value : values) {
        if (value.size() > max_string) {
            throw std::runtime_error("string too long");
        }
        out << value.size() << '\n';
        out.write(value.data(), static_cast<std::streamsize>(value.size()));
        out.put('\n');
    }
    if (!out) {
        throw std::runtime_error("write failed");
    }
}
std::deque<std::string> read_text_strings(std::istream &in, int version) {
    std::size_t count;
    if (!(in >> count) || count > max_items) {
        throw std::runtime_error("invalid count");
    }
    std::deque<std::string> values;
    for (std::size_t i = 0; i < count; ++i) {
        std::string value;
        if (version == 1) {
            if (!(in >> std::quoted(value))) {
                throw std::runtime_error("invalid string");
            }
        } else {
            std::size_t length;
            if (!(in >> length) || length > max_string || in.get() != '\n') {
                throw std::runtime_error("invalid string length");
            }
            value.resize(length);
            in.read(value.data(), static_cast<std::streamsize>(length));
            if (!in || in.get() != '\n') {
                throw std::runtime_error("truncated string");
            }
        }
        if (value.size() > max_string) {
            throw std::runtime_error("string too long");
        }
        values.push_back(std::move(value));
    }
    return values;
}
void write_text_ints(std::ostream &out, const std::deque<int> &a) {
    out << a.size() << '\n';
    for (auto n : a) {
        out << n << '\n';
    }
    if (!out) {
        throw std::runtime_error("write failed");
    }
}
std::deque<int> read_text_ints(std::istream &in) {
    std::size_t count;
    if (!(in >> count) || count > max_items) {
        throw std::runtime_error("invalid count");
    }
    std::deque<int> a;
    for (std::size_t i = 0; i < count; ++i) {
        int v;
        if (!(in >> v)) {
            throw std::runtime_error("invalid number");
        }
        a.push_back(v);
    }
    return a;
}
std::deque<std::string> hash_strings(const HashTable &table) {
    std::deque<std::string> strings;
    for (const auto &entry : table.entries()) {
        strings.push_back(entry.key);
        strings.push_back(entry.value);
    }
    return strings;
}
void restore_hash(HashTable &table, const std::deque<std::string> &strings, bool pairs) {
    for (std::size_t i = 0; i < strings.size(); ++i) {
        const auto &key = strings[i];
        if (pairs) {
            table.insert(key, strings[++i]);
        } else {
            table.insert(key);
        }
    }
}
void fill(Snapshot &s, const std::deque<std::deque<std::string>> &groups,
          const std::deque<std::deque<int>> &ints, bool pairs) {
    if (pairs && (groups[5].size() % 2 != 0 || groups[6].size() % 2 != 0)) {
        throw std::runtime_error("hash entry has no value");
    }
    s.clear();
    for (const auto &v : groups[0]) {
        s.array.push_back(v);
    }
    for (const auto &v : groups[1]) {
        s.singly.push_back(v);
    }
    for (const auto &v : groups[2]) {
        s.doubly.push_back(v);
    }

    for (auto it = groups[3].rbegin(); it != groups[3].rend(); ++it) {
        s.stack.push(*it);
    }
    for (const auto &v : groups[4]) {
        s.queue.enqueue(v);
    }
    restore_hash(s.linear, groups[5], pairs);
    restore_hash(s.double_hash, groups[6], pairs);
    for (auto x : ints[0]) {
        s.complete.insert(x);
    }

    for (auto x : ints[1]) {
        s.bst.insert(x);
    }
}
std::deque<std::deque<std::string>> groups(const Snapshot &s) {
    return {s.array.values(), s.singly.values(),      s.doubly.values(),          s.stack.values(),
            s.queue.values(), hash_strings(s.linear), hash_strings(s.double_hash)};
}
} // namespace
void Snapshot::clear() {
    array.clear();
    singly.clear();
    doubly.clear();
    stack.clear();
    queue.clear();
    linear.clear();
    double_hash.clear();
    complete.clear();
    bst.clear();
}
void save_binary(const Snapshot &s, const std::string &file) {
    std::ofstream out(file, std::ios::binary);
    if (!out) {
        throw std::runtime_error("cannot open file for write");
    }
    out.write("LR3B", 4);
    write_u32(out, 2);
    for (const auto &v : groups(s)) {
        write_strings(out, v);
    }
    write_ints(out, s.complete.level_order());
    write_ints(out, s.bst.pre_order());
}
void load_binary(Snapshot &s, const std::string &file) {
    std::ifstream in(file, std::ios::binary);
    if (!in) {
        throw std::runtime_error("cannot open file for read");
    }
    char magic[4];
    in.read(magic, 4);
    if (!in || std::string(magic, 4) != "LR3B") {
        throw std::runtime_error("invalid binary header");
    }
    const auto version = read_u32(in);
    if (version != 1 && version != 2) {
        throw std::runtime_error("invalid binary version");
    }
    std::deque<std::deque<std::string>> gs;
    for (int i = 0; i < 7; ++i) {
        gs.push_back(read_strings(in));
    }
    std::deque<std::deque<int>> ints{read_ints(in), read_ints(in)};
    fill(s, gs, ints, version == 2);
}
void save_text(const Snapshot &s, const std::string &file) {
    std::ofstream out(file, std::ios::binary);
    if (!out) {
        throw std::runtime_error("cannot open file for write");
    }
    out << "LR3T 3\n";
    for (const auto &v : groups(s)) {
        write_text_strings(out, v);
    }
    write_text_ints(out, s.complete.level_order());
    write_text_ints(out, s.bst.pre_order());
}
void load_text(Snapshot &s, const std::string &file) {
    std::ifstream in(file, std::ios::binary);
    if (!in) {
        throw std::runtime_error("cannot open file for read");
    }
    std::string magic;
    int version;
    if (!(in >> magic >> version) || magic != "LR3T" || (version < 1 || version > 3)) {
        throw std::runtime_error("invalid text header");
    }
    std::deque<std::deque<std::string>> gs;
    for (int i = 0; i < 7; ++i) {
        gs.push_back(read_text_strings(in, version));
    }
    std::deque<std::deque<int>> ints{read_text_ints(in), read_text_ints(in)};
    fill(s, gs, ints, version == 3);
}
} 
