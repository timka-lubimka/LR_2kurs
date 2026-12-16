#include "doubly_list.h"
#include <utility>
namespace lr3 {
DoublyList::~DoublyList() { clear(); }
void DoublyList::unlink(Node *n) {
    if (n->prev) {
        n->prev->next = n->next;
    } else {
        head_ = n->next;
    }
    if (n->next) {
        n->next->prev = n->prev;
    } else {
        tail_ = n->prev;
    }
    delete n;
    --size_;
}
void DoublyList::push_front(std::string v) {
    auto *n = new Node{std::move(v), nullptr, head_};
    if (head_) {
        head_->prev = n;
    } else {
        tail_ = n;
    }
    head_ = n;
    ++size_;
}
void DoublyList::push_back(std::string v) {
    auto *n = new Node{std::move(v), tail_, nullptr};
    if (tail_) {
        tail_->next = n;
    } else {
        head_ = n;
    }
    tail_ = n;
    ++size_;
}
bool DoublyList::pop_front(std::string &out) {
    if (!head_) {
        return false;
    }
    out = head_->value;
    unlink(head_);
    return true;
}
bool DoublyList::pop_back(std::string &out) {
    if (!tail_) {
        return false;
    }
    out = tail_->value;
    unlink(tail_);
    return true;
}
bool DoublyList::insert_before(const std::string &t, const std::string &v) {
    for (auto *n = head_; n; n = n->next) {
        if (n->value == t) {
            std::string value = v;
            auto *a = new Node{std::move(value), n->prev, n};
            if (n->prev) {
                n->prev->next = a;
            } else {
                head_ = a;
            }
            n->prev = a;
            ++size_;
            return true;
        }
    }
    return false;
}
bool DoublyList::insert_after(const std::string &t, const std::string &v) {
    for (auto *n = head_; n; n = n->next) {
        if (n->value == t) {
            std::string value = v;
            auto *a = new Node{std::move(value), n, n->next};
            if (n->next) {
                n->next->prev = a;
            } else {
                tail_ = a;
            }
            n->next = a;
            ++size_;
            return true;
        }
    }
    return false;
}
bool DoublyList::erase(const std::string &v) {
    for (auto *n = head_; n; n = n->next) {
        if (n->value == v) {
            unlink(n);
            return true;
        }
    }
    return false;
}
bool DoublyList::erase_before(const std::string &target) {
    for (auto *node = head_; node; node = node->next) {
        if (node->value == target && node->prev) {
            unlink(node->prev);
            return true;
        }
    }
    return false;
}
bool DoublyList::erase_after(const std::string &target) {
    for (auto *node = head_; node; node = node->next) {
        if (node->value == target && node->next) {
            unlink(node->next);
            return true;
        }
    }
    return false;
}
bool DoublyList::get(std::size_t index, std::string &out) const {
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
bool DoublyList::contains(const std::string &v) const {
    for (auto *n = head_; n; n = n->next) {
        if (n->value == v) {
            return true;
        }
    }
    return false;
}
std::deque<std::string> DoublyList::values(bool reverse) const {
    std::deque<std::string> v;
    if (reverse) {
        for (auto *n = tail_; n; n = n->prev) {
            v.push_back(n->value);
        }
    } else {
        for (auto *n = head_; n; n = n->next) {
            v.push_back(n->value);
        }
    }
    return v;
}
void DoublyList::clear() noexcept {
    while (head_) {
        auto *n = head_;
        head_ = n->next;
        delete n;
    }
    tail_ = nullptr;
    size_ = 0;
}
std::size_t DoublyList::size() const noexcept { return size_; }
bool DoublyList::empty() const noexcept { return size_ == 0; }
} // namespace lr3
