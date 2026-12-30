#pragma once
#include <cstddef>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace dsa {
class BoundedStack {
    std::vector<int> data_;
    std::size_t capacity_;
public:
    explicit BoundedStack(std::size_t capacity) : capacity_(capacity) { data_.reserve(capacity); }
    bool push(int value) {
        if (data_.size() == capacity_) return false;
        data_.push_back(value); return true;
    }
    std::optional<int> pop() {
        if (data_.empty()) return std::nullopt;
        const int value = data_.back(); data_.pop_back(); return value;
    }
    std::optional<int> peek() const { return data_.empty() ? std::nullopt : std::optional<int>{data_.back()}; }
    std::size_t size() const { return data_.size(); }
};
class CircularQueue {
    std::vector<int> data_;
    std::size_t head_ = 0, size_ = 0;
public:
    explicit CircularQueue(std::size_t capacity) : data_(capacity) {}
    bool enqueue(int value) {
        if (size_ == data_.size()) return false;
        data_[(head_ + size_) % data_.size()] = value; ++size_; return true;
    }
    std::optional<int> dequeue() {
        if (!size_) return std::nullopt;
        const int value = data_[head_]; head_ = (head_ + 1) % data_.size(); --size_; return value;
    }
    std::optional<int> front() const { return size_ ? std::optional<int>{data_[head_]} : std::nullopt; }
    std::size_t size() const { return size_; }
};
class LinkedList {
    struct Node { int value; std::unique_ptr<Node> next; explicit Node(int v) : value(v) {} };
    std::unique_ptr<Node> head_;
public:
    LinkedList() = default;
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;
    ~LinkedList() { while (head_) { auto node = std::move(head_); head_ = std::move(node->next); } }
    void append(int value) {
        auto* link = &head_;
        while (*link) link = &(*link)->next;
        *link = std::make_unique<Node>(value);
    }
    bool contains(int value) const {
        for (auto* n = head_.get(); n; n = n->next.get()) if (n->value == value) return true;
        return false;
    }
    bool erase_first(int value) {
        auto* link = &head_;
        while (*link && (*link)->value != value) link = &(*link)->next;
        if (!*link) return false;
        auto removed = std::move(*link); *link = std::move(removed->next); return true;
    }
    std::vector<int> values() const {
        std::vector<int> out;
        for (auto* n = head_.get(); n; n = n->next.get()) out.push_back(n->value);
        return out;
    }
};
class BinarySearchTree {
    struct Node { int value; std::unique_ptr<Node> left, right; explicit Node(int v) : value(v) {} };
    std::unique_ptr<Node> root_;
    static void visit(const Node* n, int order, std::vector<int>& out) {
        if (!n) return;
        if (order == 0) out.push_back(n->value);
        visit(n->left.get(), order, out);
        if (order == 1) out.push_back(n->value);
        visit(n->right.get(), order, out);
        if (order == 2) out.push_back(n->value);
    }
    std::unique_ptr<Node>* locate(int value) {
        auto* link = &root_;
        while (*link && (*link)->value != value)
            link = value < (*link)->value ? &(*link)->left : &(*link)->right;
        return link;
    }
public:
    BinarySearchTree() = default;
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;
    // Rotations release a degenerate tree without recursive destruction.
    ~BinarySearchTree() {
        while (root_) {
            if (root_->left) {
                auto left = std::move(root_->left);
                root_->left = std::move(left->right);
                left->right = std::move(root_);
                root_ = std::move(left);
            } else {
                auto old = std::move(root_);
                root_ = std::move(old->right);
            }
        }
    }
    bool insert(int value) {
        auto* link = locate(value);
        if (*link) return false;
        *link = std::make_unique<Node>(value); return true;
    }
    bool contains(int value) const {
        auto* n = root_.get();
        while (n && n->value != value) n = value < n->value ? n->left.get() : n->right.get();
        return n != nullptr;
    }
    bool erase(int value) {
        auto* link = locate(value);
        if (!*link) return false;
        if ((*link)->left && (*link)->right) {
            auto* successor = &(*link)->right;
            while ((*successor)->left) successor = &(*successor)->left;
            (*link)->value = (*successor)->value;
            link = successor;
        }
        auto old = std::move(*link);
        *link = old->left ? std::move(old->left) : std::move(old->right);
        return true;
    }
    std::vector<int> preorder() const { std::vector<int> out; visit(root_.get(), 0, out); return out; }
    std::vector<int> inorder() const { std::vector<int> out; visit(root_.get(), 1, out); return out; }
    std::vector<int> postorder() const { std::vector<int> out; visit(root_.get(), 2, out); return out; }
};
}
