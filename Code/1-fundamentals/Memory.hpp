#pragma once

#include <stdexcept>
#include <utility>

class IntBuffer {
  int* data_ = nullptr;
  int size_ = 0;

 public:
  explicit IntBuffer(int n) {
    data_ = new int[n]();
    size_ = n;
  }

  ~IntBuffer() {
    delete[] data_; size_ = 0;
  }

  IntBuffer(const IntBuffer& other) {
    int n = other.size_;
    int* arr = new int[n]();
    for (int i{}; i < n; ++i) arr[i] = other.data_[i];
    data_ = arr;
    size_ = n;
  }
  
  IntBuffer& operator=(const IntBuffer& other) {
    if (this == &other) return *this;

    IntBuffer temp(other);

    std::swap(data_, temp.data_);
    std::swap(size_, temp.size_);
      
    return *this;
  }
  
  IntBuffer(IntBuffer&& other) noexcept {
    data_ = other.data_;
    size_ = other.size_;

    other.data_ = nullptr; 
    other.size_ = 0;
  }
  
  IntBuffer& operator=(IntBuffer&& other) noexcept {
    if (this == &other) return *this;

    delete[] data_;
    
    data_ = other.data_;
    size_ = other.size_;
    
    other.data_ = nullptr;
    other.size_ = 0;
    
    return *this;
  }

  int size() const { return size_; }
  int& operator[](int i) { return data_[i]; }
  const int& operator[](int i) const { return data_[i]; }
  
  int& at(int i) {
    if (i < 0 || i >= size_) throw std::out_of_range("invalid idx");
    return data_[i];
  }
  
  const int& at(int i) const {
    if (i < 0 || i >= size_) throw std::out_of_range("invalid idx");
    return data_[i];
  }

  void resize(int n) {
    int* newData = new int[n]();
    int threshold = std::min(size_, n);
    for (int i{}; i < threshold; ++i) newData[i] = data_[i];
    delete[] data_;
    data_ = newData;
    size_ = n;
  }
};
