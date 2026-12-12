#pragma once

#include <algorithm>
#include <stdexcept>
#include <utility>
#include <vector>

class MinHeap {
  std::vector<int> a_;

  void siftUp(int i) {
      while (i > 0) {
          int parent = (i - 1) / 2;
          if (a_[parent] <= a_[i]) break;
          std::swap(a_[parent], a_[i]);
          i = parent;
      }
  }

  void siftDown(int i) {
      int n = size();
      while (2 * i + 1 < n) {
          int left = 2 * i + 1;
          int right = 2 * i + 2;
          int smallest = i;

          if (left < n && a_[left] < a_[smallest]) smallest = left;
          if (right < n && a_[right] < a_[smallest]) smallest = right;
          if (smallest == i) break;

          std::swap(a_[i], a_[smallest]);
          i = smallest;
      }
  }

public:
  MinHeap() = default;

  explicit MinHeap(std::vector<int> values) : a_(std::move(values)) {
      for (int i = size() / 2 - 1; i >= 0; --i) {
          siftDown(i);
      }
  }

  void push(int value) {
      a_.push_back(value);
      siftUp(size() - 1);
  }

  int top() const {
      if (empty()) throw std::out_of_range("Empty");
      return a_[0];
  }

  void pop() {
      if (empty()) throw std::out_of_range("Empty");
      std::swap(a_[0], a_.back());
      a_.pop_back();
      if (!empty()) siftDown(0);
  }

  int size() const { return static_cast<int>(a_.size()); }
  bool empty() const { return a_.empty(); }
  const std::vector<int>& data() const { return a_; }
};

// max version
void maxSiftDown(std::vector<int>& a, int i, int end) {
  while (2 * i + 1 < end) {
      int left = 2 * i + 1;
      int right = 2 * i + 2;
      int largest = i;

      if (left < end && a[left] > a[largest]) largest = left;
      if (right < end && a[right] > a[largest]) largest = right;
      if (largest == i) break;

      std::swap(a[i], a[largest]);
      i = largest;
  }
}

void heapSort(std::vector<int>& a) {
  int n = static_cast<int>(a.size());
  // max heapify
  for (int i = n / 2 - 1; i >= 0; --i) {
      maxSiftDown(a, i, n);
  }

  // put k largest to n - k position 
  for (int end = n - 1; end > 0; --end) {
      std::swap(a[0], a[end]);
      maxSiftDown(a, 0, end);
  }
}

std::vector<int> kSmallest(const std::vector<int>& a, int k) {
  if (k < 0) return {};
  std::vector<int> res{};
  MinHeap p(a);
  int count = std::min(k, p.size());
  res.reserve(count);
  
  for (int i = 0; i < count; ++i) { res.push_back(p.top()); p.pop(); }
  return res;
}
