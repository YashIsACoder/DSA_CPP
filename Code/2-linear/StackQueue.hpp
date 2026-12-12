#pragma once

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <class T>
class Stack {
  std::vector<T> items_;

 public:
  void push(const T& value) { items_.push_back(value); }

  void pop() {
    if (items_.empty()) throw std::out_of_range("pop on empty stack");
    items_.pop_back();
  }

  T& top() {
    if (items_.empty()) throw std::out_of_range("top on empty stack");
    return items_.back();
  }

  int size() const { return static_cast<int>(items_.size()); }
  bool empty() const { return items_.empty(); }
};

template <class T>
class RingQueue {
  std::vector<T> buf_;
  int head_ = 0;
  int count_ = 0;

  void grow() {
    std::vector<T> bigger(buf_.size() * 2);
    for (int i = 0; i < count_; ++i) {
      bigger[i] = std::move(buf_[(head_ + i) % buf_.size()]);
    }
    buf_ = std::move(bigger);
    head_ = 0;
  }

 public:
  RingQueue() : buf_(4) {}

  void push(const T& value) {
    if (count_ == capacity()) grow();
    buf_[(head_ + count_) % buf_.size()] = value;
    ++count_;
  }

  void pop() {
    if (count_ == 0) throw std::out_of_range("pop on empty queue");
    buf_[head_] = T();
    head_ = (head_ + 1) % capacity();
    --count_;
  }

  T& front() {
    if (count_ == 0) throw std::out_of_range("front on empty queue");
    return buf_[head_];
  }

  int size() const { return count_; }
  bool empty() const { return count_ == 0; }
  int capacity() const { return static_cast<int>(buf_.size()); }
};

int evalRPN(const std::vector<std::string>& tokens) {
  Stack<int> st;
  for (const std::string& tok : tokens) {
    if (tok == "+" || tok == "-" || tok == "*" || tok == "/") {
      if (st.size() < 2) throw std::invalid_argument("not enough operands");
      int b = st.top(); st.pop();
      int a = st.top(); st.pop();
      if (tok == "+") st.push(a + b);
      else if (tok == "-") st.push(a - b);
      else if (tok == "*") st.push(a * b);
      else {
        if (b == 0) throw std::invalid_argument("division by zero");
        st.push(a / b);
      }
    } else {
      std::size_t used = 0;
      int value;
      try {
        value = std::stoi(tok, &used);
      } catch (const std::exception&) {
        throw std::invalid_argument("bad token");
      }
      if (used != tok.size()) throw std::invalid_argument("bad token");
      st.push(value);
    }
  }
  if (st.size() != 1) throw std::invalid_argument("malformed expression");
  return st.top();
}
