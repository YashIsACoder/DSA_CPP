#pragma once

#include <utility>
#include <vector>

struct Item {
  int key;
  int id;
};

// Helper: sort the half-open range [lo, hi) of a. scratch is as big as a and shared by every call.
void mergeSortRange(std::vector<Item>& a, std::vector<Item>& scratch, int lo, int hi) {
  if (hi - lo <= 1) return;

  int mid = lo + (hi - lo) / 2;
  mergeSortRange(a, scratch, lo, mid);
  mergeSortRange(a, scratch, mid, hi);

  int i = lo;
  int j = mid;
  int k = lo;

  while (i < mid && j < hi) {
    // left for stability
    if (a[i].key <= a[j].key) scratch[k++] = a[i++];
    else scratch[k++] = a[j++];
  }

  // Copy any remaining elements from either half
  while (i < mid) scratch[k++] = a[i++];
  while (j < hi) scratch[k++] = a[j++];

  // Copy the merged range back into the original vector
  for (int idx = lo; idx < hi; ++idx)
      a[idx] = scratch[idx];
}

void mergeSort(std::vector<Item>& a) {
  std::vector<Item> tmp(a.size());
  mergeSortRange(a, tmp, 0, a.size());
}

int lomuto(std::vector<int>& a, int lo, int hi) {
  int pivot = a[hi];
  int i = lo;

  for (int j = lo; j < hi; ++j) {
    if (a[j] < pivot) {
      std::swap(a[j], a[i]);
      ++i; 
    }
  }

  std::swap(a[i], a[hi]);
  return i;
}

// Helper: sort the half-open range [lo, hi) of a.
void quickSortRange(std::vector<int>& a, int lo, int hi) {
  if (hi - lo <= 1) return;

  // minimise worst case where last element is max  by choosing middle element as last element for lomuto
  int mid = lo + (hi - lo) / 2;
  std::swap(a[mid], a[hi - 1]);

  // inclusive lomuto 
  int p = lomuto(a, lo, hi - 1);

  int right = p + 1;
  for (int k = p + 1; k < hi; ++k) {
    // if curr item is same as p, push it next to p 
    if (a[k] == a[p]) {
      std::swap(a[k], a[right]);
      right++;
    }
  }

  // Divide and Conquer, skip all vals with a[p] as its already in final sorted pos.
  quickSortRange(a, lo, p);
  quickSortRange(a, right, hi);
}

void quickSort(std::vector<int>& a) {
  quickSortRange(a, 0, a.size());
}

int lowerBound(const std::vector<int>& a, int x) {
  int lo = 0; int hi = a.size();

  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;

    if (a[mid] < x) lo = mid + 1;
    else hi = mid;
  }
  
  return lo;
}

int upperBound(const std::vector<int>& a, int x) {
  int lo = 0; int hi = a.size();

  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;

    if (a[mid] <= x) lo = mid + 1;
    else hi = mid;
  }
  
  return lo;
}
