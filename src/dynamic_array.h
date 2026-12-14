#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

template <typename T>
class DynamicArray {
public:
    class Iterator {
    public:
        explicit Iterator(const T* element) : element_(element) {}

        const T& operator*() const { return *element_; }

        Iterator& operator++() {
            ++element_;
            return *this;
        }

        bool operator!=(const Iterator& other) const { return element_ != other.element_; }

    private:
        const T* element_;
    };

    DynamicArray() = default;

    DynamicArray(DynamicArray&& other) noexcept
        : data_(std::move(other.data_)),
          size_(std::exchange(other.size_, 0)),
          capacity_(std::exchange(other.capacity_, 0)) {}

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this != &other) {
            data_ = std::move(other.data_);
            size_ = std::exchange(other.size_, 0);
            capacity_ = std::exchange(other.capacity_, 0);
        }
        return *this;
    }

    std::size_t size() const noexcept {
        return size_;
    }

    Iterator begin() const { return Iterator(data_.get()); }
    Iterator end() const { return Iterator(size_ == 0 ? data_.get() : data_.get() + size_); }

    T& operator[](std::size_t index) {
        return data_[index];
    }

    const T& operator[](std::size_t index) const {
        return data_[index];
    }

    void push_back(const T& value) {
        insert(size_, value);
    }

    void push_back(T&& value) {
        insert(size_, std::move(value));
    }

    void insert(std::size_t index, T value) {
        if (index > size_) {
            throw std::out_of_range("insert index");
        }
        if (size_ == capacity_) {
            grow();
        }
        for (std::size_t position = size_; position > index; --position) {
            data_[position] = std::move(data_[position - 1]);
        }
        data_[index] = std::move(value);
        ++size_;
    }

    void erase(std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("erase index");
        }
        for (std::size_t position = index; position + 1 < size_; ++position) {
            data_[position] = std::move(data_[position + 1]);
        }
        data_[size_ - 1] = T{};
        --size_;
    }

private:
    void grow() {
        const std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
        auto new_data = std::make_unique<T[]>(new_capacity);
        for (std::size_t index = 0; index < size_; ++index) {
            new_data[index] = std::move(data_[index]);
        }
        data_ = std::move(new_data);
        capacity_ = new_capacity;
    }

    std::unique_ptr<T[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
