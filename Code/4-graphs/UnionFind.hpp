#pragma once

#include <vector>

class UnionFind {
  std::vector<int> parent_;
  std::vector<int> size_;
  int components_;
  
  int findRoot(int x) {
    while (parent_[x] != x) x = parent_[x];
    return x; 
  }
 
public:
  explicit UnionFind(int n) : parent_(n), size_(n, 1), components_(n) {
    for (int i = 0; i < n; ++i) parent_[i] = i;
  }
  
  int find(int x) { 
    while (parent_[x] != x) {
      parent_[x] = parent_[parent_[x]];
      x = parent_[x];
    }
    return x; 
  }
  
  bool unite(int a, int b) { 
    int ra = find(a); int rb = find(b);
    if (ra == rb) return false;
    if (sizeOf(ra) < sizeOf(rb)) std::swap(ra, rb);
    parent_[rb] = ra;
    size_[ra] += size_[rb];
    --components_;
    return true;
  }
  
  bool connected(int a, int b) { 
    return findRoot(a) == findRoot(b);
  }
  
  int components() const { 
    return components_; 
  }
  
  int sizeOf(int x) { 
    return size_[findRoot(x)];
  }
};
