#include "singly_list.h"
#include <stdexcept>
#include <utility>
namespace lr3 {
SinglyList::~SinglyList() { clear(); }
void SinglyList::push_front(std::string v) {
    head_ = new Node{std::move(v), head_};
    if (!tail_) {
        tail_ = head_;
    }
    ++size_;
}
void SinglyList::push_back(std::string v) {
    auto *n = new Node{std::move(v), nullptr};
    if (tail_) {
        tail_->next = n;
    } else {
        head_ = n;
    }
    tail_ = n;
    ++size_;
}
bool SinglyList::pop_front(std::string &out) {
    if (!head_) {
        return false;
    }
    auto *n = head_;
    out = n->value;
    unlink(nullptr, n);
    return true;
}
void SinglyList::unlink(Node *previous, Node *node) {
    if (previous) {
        previous->next = node->next;
    } else {
        head_ = node->next;
    }
    if (tail_ == node) {
        tail_ = previous;
    }
    delete node;
    --size_;
}
bool SinglyList::pop_back(std::string &out) {
    if (!tail_) {
        return false;
    }
    Node *previous = nullptr;
    for (auto *node = head_; node != tail_; node = node->next) {
        previous = node;
    }
    out = tail_->value;
    unlink(previous, tail_);
    return true;
}
bool SinglyList::insert_before(const std::string &target, const std::string &value) {
    Node **link = &head_;
    while (*link) {
        if ((*link)->value == target) {
            std::string copy = value;
            *link = new Node{std::move(copy), *link};
            ++size_;
            return true;
        }
        link = &(*link)->next;
    }
    return false;
}
bool SinglyList::insert_after(const std::string &target, const std::string &v) {
    for (auto *n = head_; n; n = n->next) {
        if (n->value == target) {
            std::string value = v;
            auto *added = new Node{std::move(value), n->next};
            n->next = added;
            if (tail_ == n) {
                tail_ = added;
            }
            ++size_;
            return true;
        }
    }
    return false;
}
bool SinglyList::erase(const std::string &v) {
    Node *prev = nullptr;
    for (auto *n = head_; n; prev = n, n = n->next) {
        if (n->value == v) {
            unlink(prev, n);
            return true;
        }
    }
    return false;
}
bool SinglyList::erase_before(const std::string &target) {
    Node *previous = nullptr;
    for (auto *node = head_; node && node->next; node = node->next) {
        if (node->next->value == target) {
            unlink(previous, node);
            return true;
        }
        previous = node;
    }
    return false;
}
bool SinglyList::erase_after(const std::string &target) {
    for (auto *node = head_; node && node->next; node = node->next) {
        if (node->value == target) {
            unlink(node, node->next);
            return true;
        }
    }
    return false;
}
bool SinglyList::get(std::size_t index, std::string &out) const {
    if (index >= size_) {
        return false;
    }
    auto *node = head_;
    for (std::size_t i = 0; i < index; ++i) {
        node = node->next;
    }
    out = node->value;
    return true;
}
bool SinglyList::contains(const std::string &v) const {
    for (auto *n = head_; n; n = n->next) {
        if (n->value == v) {
            return true;
        }
    }
    return false;
}
const std::string &SinglyList::front() const {
    if (!head_) {
        throw std::out_of_range("SinglyList::front");
    }
    return head_->value;
}
std::deque<std::string> SinglyList::values() const {
    std::deque<std::string> v;
    for (auto *n = head_; n; n = n->next) {
        v.push_back(n->value);
    }
    return v;
}
void SinglyList::clear() noexcept {
    while (head_) {
        auto *n = head_;
        head_ = head_->next;
        delete n;
    }
    tail_ = nullptr;
    size_ = 0;
}
std::size_t SinglyList::size() const noexcept { return size_; }
bool SinglyList::empty() const noexcept { return size_ == 0; }
} // namespace lr3
