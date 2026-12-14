#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class SinglyLinkedList {
    struct Node {
        T value;
        Node* next;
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

    SinglyLinkedList() = default;
    ~SinglyLinkedList() { clear(); }

    SinglyLinkedList(SinglyLinkedList&& other) noexcept
        : head_(std::exchange(other.head_, nullptr)), size_(std::exchange(other.size_, 0)) {}

    SinglyLinkedList& operator=(SinglyLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = std::exchange(other.head_, nullptr);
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
        if (index == 0) {
            head_ = new Node{std::move(value), head_};
        } else {
            Node* previous = node_at(index - 1);
            previous->next = new Node{std::move(value), previous->next};
        }
        ++size_;
    }

    void erase(std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("erase index");
        }
        Node* removed = head_;
        if (index == 0) {
            head_ = head_->next;
        } else {
            Node* previous = node_at(index - 1);
            removed = previous->next;
            previous->next = removed->next;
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
    std::size_t size_ = 0;
};
