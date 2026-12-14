#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class DoublyLinkedList {
    struct Node {
        T value;
        Node* next;
        Node* previous;
    };

public:
    class Iterator {
    public:
        explicit Iterator(const Node* node) : node_(node) {}

        const T& operator*() const { return node_->value; }

        Iterator& operator++() {
            node_ = node_->next;
            return *this;
        }

        bool operator!=(const Iterator& other) const { return node_ != other.node_; }

    private:
        const Node* node_;
    };

    DoublyLinkedList() = default;
    ~DoublyLinkedList() { clear(); }

    DoublyLinkedList(DoublyLinkedList&& other) noexcept
        : head_(std::exchange(other.head_, nullptr)),
          tail_(std::exchange(other.tail_, nullptr)), size_(std::exchange(other.size_, 0)) {}

    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = std::exchange(other.head_, nullptr);
            tail_ = std::exchange(other.tail_, nullptr);
            size_ = std::exchange(other.size_, 0);
        }
        return *this;
    }

    std::size_t size() const noexcept { return size_; }
    T& operator[](std::size_t index) { return node_at(index)->value; }
    const T& operator[](std::size_t index) const { return node_at(index)->value; }

    Iterator begin() const { return Iterator(head_); }
    Iterator end() const { return Iterator(nullptr); }

    void push_back(const T& value) { insert(size_, value); }
    void push_back(T&& value) { insert(size_, std::move(value)); }

    void insert(std::size_t index, T value) {
        if (index > size_) {
            throw std::out_of_range("insert index");
        }
        Node* next = index == size_ ? nullptr : node_at(index);
        Node* previous = next != nullptr ? next->previous : tail_;
        Node* inserted = new Node{std::move(value), next, previous};
        if (previous != nullptr) {
            previous->next = inserted;
        } else {
            head_ = inserted;
        }
        if (next != nullptr) {
            next->previous = inserted;
        } else {
            tail_ = inserted;
        }
        ++size_;
    }

    void erase(std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("erase index");
        }
        Node* removed = node_at(index);
        if (removed->previous != nullptr) {
            removed->previous->next = removed->next;
        } else {
            head_ = removed->next;
        }
        if (removed->next != nullptr) {
            removed->next->previous = removed->previous;
        } else {
            tail_ = removed->previous;
        }
        delete removed;
        --size_;
    }

private:
    Node* node_at(std::size_t index) const {
        Node* node = head_;
        for (std::size_t position = 0; position < index; ++position) {
            node = node->next;
        }
        return node;
    }

    void clear() noexcept {
        while (head_ != nullptr) {
            Node* removed = head_;
            head_ = head_->next;
            delete removed;
        }
    }

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
};
