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
    head_ = n->next;
    if (!head_) {
        tail_ = nullptr;
    }
    delete n;
    --size_;
    return true;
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
            if (prev) {
                prev->next = n->next;
            } else {
                head_ = n->next;
            }
            if (tail_ == n) {
                tail_ = prev;
            }
            delete n;
            --size_;
            return true;
        }
    }
    return false;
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
