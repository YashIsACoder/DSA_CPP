#pragma once

#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

// One random engine for the whole program, seeded once. rng() returns the next random number.
std::mt19937 rng(20260101);

// A uniformly random index in [lo, hi]. A fixed choice (always first or last) is quadratic on sorted input.
int randomIndex(int lo, int hi) {
  std::uniform_int_distribution<int> int_dist(lo, hi); 
  return int_dist(rng);
}

// Three-way partition of a[lo..hi] around the value v, in place. Afterwards
// a[lo..lt-1] < v, a[lt..gt] == v, a[gt+1..hi] > v, so every copy of v sits at its final sorted index.
struct Split {
  int lt;
  int gt;
};

Split partition3(std::vector<int>& a, int lo, int hi, int v) {
  int lt = lo;
  int i = lo;
  int gt = hi;

  while (i <= gt) {
    if (a[i] < v) std::swap(a[i++], a[lt++]);
    else if (a[i] > v) std::swap(a[i], a[gt--]);
    else ++i;
  }
  
  return {lt, gt};
}

int quickselect(std::vector<int>& a, int k) {

  if (k < 0 || k >= a.size()) throw std::out_of_range("Outside bounds");

  int lo = 0; int hi = static_cast<int>(a.size()) - 1;

  while (lo <= hi) {
    if (lo == hi) return a[lo];
    
    Split res = partition3(a, lo, hi, a[randomIndex(lo, hi)]);
    auto lt = res.lt; auto gt = res.gt;
    if (lt <= k && k <= gt) {
      return a[k];
    } else if (k < lt) {
      hi = lt - 1;
    } else {
      lo = gt + 1;
    }
  }

  return 1;
}

int kthLargest(std::vector<int> a, int k) {
  int target = static_cast<int>(a.size()) - k;  
  return quickselect(a, target);
}
