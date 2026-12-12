#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

template <class T>
class LinkedList {
    struct Node {
        T value;
        Node* next;
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

    void clear() {
        Node* curr = head_;

        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }

        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

public:
    LinkedList() = default;

    LinkedList(const LinkedList& other) {
        for (Node* curr = other.head_; curr; curr = curr->next) {
            push_back(curr->value);
        }
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this == &other) {
            return *this;
        }

        clear();

        for (Node* curr = other.head_; curr; curr = curr->next) {
            push_back(curr->value);
        }

        return *this;
    }

    ~LinkedList() {
        clear();
    }

    void push_front(const T& value) {
        Node* newHead = new Node{value, head_};

        head_ = newHead;

        if (size_ == 0) {
            tail_ = newHead;
        }

        ++size_;
    }

    void push_back(const T& value) {
        Node* newTail = new Node{value, nullptr};

        if (!tail_) {
            head_ = tail_ = newTail;
        } else {
            tail_->next = newTail;
            tail_ = newTail;
        }

        ++size_;
    }

    T pop_front() {
        if (!head_) {
            throw std::out_of_range("pop_front on empty list");
        }

        Node* remove = head_;
        T value = remove->value;

        head_ = remove->next;
        delete remove;

        --size_;

        if (size_ == 0) {
            tail_ = nullptr;
        }

        return value;
    }

    T pop_back() {
        if (!head_) {
            throw std::out_of_range("pop_back on empty list");
        }

        if (head_ == tail_) {
            T value = head_->value;

            delete head_;

            head_ = nullptr;
            tail_ = nullptr;
            size_ = 0;

            return value;
        }

        Node* curr = head_;

        while (curr->next != tail_) {
            curr = curr->next;
        }

        T value = tail_->value;

        delete tail_;
        tail_ = curr;
        tail_->next = nullptr;

        --size_;

        return value;
    }

    void insert(std::size_t i, const T& value) {
        if (i > size_) {
            throw std::out_of_range("insert out of bounds");
        }

        if (i == 0) {
            push_front(value);
            return;
        }

        if (i == size_) {
            push_back(value);
            return;
        }

        Node* curr = head_;

        for (std::size_t j = 0; j < i - 1; ++j) {
            curr = curr->next;
        }

        Node* newNode = new Node{value, curr->next};
        curr->next = newNode;

        ++size_;
    }

    void erase(std::size_t i) {
        if (i >= size_) {
            throw std::out_of_range("erase out of bounds");
        }

        if (i == 0) {
            pop_front();
            return;
        }

        if (i == size_ - 1) {
            pop_back();
            return;
        }

        Node* curr = head_;

        for (std::size_t j = 0; j < i - 1; ++j) {
            curr = curr->next;
        }

        Node* remove = curr->next;
        curr->next = remove->next;

        delete remove;
        --size_;
    }

    T& at(std::size_t i) {
        if (i >= size_) {
            throw std::out_of_range("index out of bounds");
        }

        Node* curr = head_;

        for (std::size_t j = 0; j < i; ++j) {
            curr = curr->next;
        }

        return curr->value;
    }

    int find(const T& value) const {
        Node* curr = head_;
        int i = 0;

        while (curr) {
            if (curr->value == value) {
                return i;
            }

            curr = curr->next;
            ++i;
        }

        return -1;
    }

    void reverse() {
        Node* prev = nullptr;
        Node* curr = head_;

        tail_ = head_;

        while (curr) {
            Node* next = curr->next;

            curr->next = prev;
            prev = curr;
            curr = next;
        }

        head_ = prev;
    }

    std::size_t size() const {
        return size_;
    }

    bool empty() const {
        return size_ == 0;
    }

    std::vector<T> toVector() const {
        std::vector<T> v;
        v.reserve(size_);

        Node* curr = head_;

        while (curr) {
            v.push_back(curr->value);
            curr = curr->next;
        }

        return v;
    }
};
