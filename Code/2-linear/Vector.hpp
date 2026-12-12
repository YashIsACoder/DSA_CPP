#pragma once

#include <cstddef>
#include <new>
#include <stdexcept>
#include <utility>

template <class T>
class Vector {
    T* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

    // Raw storage for n elements. No constructors run.
    T* allocate(size_t n) const {
        if (n == 0) return nullptr;
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    // Move/copy the live elements into a fresh block of exactly newCapacity slots,
    // destroy the originals, and free the old block.
    void relocate(size_t newCapacity) {
        T* newData = allocate(newCapacity);
        size_t i = 0;
        try {
            for (; i < size_; ++i) {
                new (newData + i) T(std::move_if_noexcept(data_[i]));
            }
        } catch (...) {
            // If an element constructor throws, roll back and clean up newData
            for (size_t j = 0; j < i; ++j) {
                newData[j].~T();
            }
            ::operator delete(newData);
            throw;
        }

        // Successfully relocated: destroy old objects and free old memory block
        for (size_t j = 0; j < size_; ++j) {
            data_[j].~T();
        }
        ::operator delete(data_);

        data_ = newData;
        capacity_ = newCapacity;
    }

public:
    Vector() = default;

    // Copy Constructor - Deep Copy
    Vector(const Vector& other) {
        T* newData = allocate(other.capacity_);
        size_t i = 0;
        try {
            for (; i < other.size_; ++i) {
                new (newData + i) T(other.data_[i]);
            }
        } catch (...) {
            for (size_t j = 0; j < i; ++j) {
                newData[j].~T();
            }
            ::operator delete(newData);
            throw;
        }
        data_ = newData;
        size_ = other.size_;
        capacity_ = other.capacity_;
    }

    // Copy Assignment Operator - Exception-safe Copy-and-Swap
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector temp(other);
            std::swap(data_, temp.data_);
            std::swap(size_, temp.size_);
            std::swap(capacity_, temp.capacity_);
        }
        return *this;
    }

    // Destructor - Clean up all elements and raw memory
    ~Vector() {
        for (size_t i = 0; i < size_; ++i) data_[i].~T();
        ::operator delete(data_);
    }

    // Modifiers
    void push_back(const T& value) {
      if (size_ == capacity_) {
        T tmp = value;
        size_t newCap = capacity_ == 0 ? 1 : 2 * capacity_;
        relocate(newCap);
        new (data_ + size_) T(std::move(tmp));
      } else {
        new (data_ + size_) T(value);
      }
      ++size_;
    }

    void pop_back() {
      if (size_ == 0) throw std::out_of_range("Nothing to pop");
      if (size_ > 0) {
        data_[size_ - 1].~T();
        --size_;
      }
    }

    // Element Access
    T& operator[](size_t i) { return data_[i]; }
    const T& operator[](size_t i) const { return data_[i]; }

    T& at(size_t i) {
        if (i >= size_) throw std::out_of_range("Vector index out of range");
        return data_[i];
    }

    const T& at(size_t i) const {
        if (i >= size_) throw std::out_of_range("Vector index out of range");
        return data_[i];
    }

    // Capacity
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    void reserve(size_t n) {
        if (n > capacity_)
            relocate(n);
    }
};
