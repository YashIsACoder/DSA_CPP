#include "academy_test.hpp"
#include <algorithm>
#include <stdexcept>
#include <vector>

#include "Heap.hpp"

static unsigned g_seed = 777u;
static unsigned rnd() { g_seed = g_seed * 1664525u + 1013904223u; return g_seed >> 8; }

static bool isHeap(const std::vector<int>& a) {
  for (int i = 1; i < (int)a.size(); ++i) if (a[(i - 1) / 2] > a[i]) return false;
  return true;
}

static void oracleSiftDown(std::vector<int>& a, int i, int n) {
  while (true) {
    int smallest = i, left = 2 * i + 1, right = 2 * i + 2;
    if (left < n && a[left] < a[smallest]) smallest = left;
    if (right < n && a[right] < a[smallest]) smallest = right;
    if (smallest == i) break;
    std::swap(a[i], a[smallest]);
    i = smallest;
  }
}

static std::vector<int> oracleHeapify(std::vector<int> a) {
  int n = (int)a.size();
  for (int i = n / 2 - 1; i >= 0; --i) oracleSiftDown(a, i, n);
  return a;
}

static std::vector<int> drain(MinHeap& h) {
  std::vector<int> out;
  while (!h.empty()) { out.push_back(h.top()); h.pop(); }
  return out;
}

TEST(push_pop_order) {
  MinHeap h;
  for (int v : {5, 3, 8, 1, 9, 2, 7, 6, 4, 0}) h.push(v);
  CHECK_EQ(h.size(), 10);
  CHECK_EQ(h.top(), 0);
  CHECK_EQ(drain(h), (std::vector<int>{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}));
  CHECK(h.empty());
  h.push(4);
  CHECK_EQ(h.top(), 4);
  std::vector<int> v(500);
  for (int& x : v) x = (int)(rnd() % 10000);
  MinHeap g;
  for (int x : v) g.push(x);
  std::sort(v.begin(), v.end());
  CHECK_EQ(drain(g), v);
}

TEST(empty_throws_and_size) {
  MinHeap h;
  CHECK(h.empty());
  CHECK_EQ(h.size(), 0);
  CHECK_THROWS(h.top(), std::out_of_range);
  CHECK_THROWS(h.pop(), std::out_of_range);
  h.push(1);
  CHECK_EQ(h.size(), 1);
  CHECK(!h.empty());
  h.pop();
  CHECK(h.empty());
  CHECK_THROWS(h.top(), std::out_of_range);
  CHECK_THROWS(h.pop(), std::out_of_range);
  CHECK_EQ(h.size(), 0);
}

TEST(heap_property_after_every_push) {
  MinHeap h;
  int smallest = 1 << 30;
  for (int i = 0; i < 500; ++i) {
    int v = (int)(rnd() % 1000);
    h.push(v);
    smallest = std::min(smallest, v);
    CHECK_EQ((int)h.data().size(), h.size());
    CHECK(isHeap(h.data()));
    CHECK_EQ(h.top(), smallest);
  }
  for (int i = 0; i < 200; ++i) {
    h.pop();
    CHECK(isHeap(h.data()));
    CHECK_EQ((int)h.data().size(), h.size());
  }
}

TEST(duplicates_and_negatives) {
  MinHeap h;
  for (int v : {3, -1, 3, 3, -7, 0, -1, 5, 5, -7}) h.push(v);
  CHECK(isHeap(h.data()));
  CHECK_EQ(drain(h), (std::vector<int>{-7, -7, -1, -1, 0, 3, 3, 3, 5, 5}));
  MinHeap same;
  for (int i = 0; i < 100; ++i) same.push(4);
  CHECK_EQ(same.size(), 100);
  CHECK_EQ(same.top(), 4);
  for (int i = 0; i < 100; ++i) same.pop();
  CHECK(same.empty());
}

TEST(heapify_matches_bottom_up) {
  for (int n = 0; n <= 40; ++n) {
    std::vector<int> v(n);
    for (int i = 0; i < n; ++i) v[i] = i * 3 + 1;
    for (int i = n - 1; i > 0; --i) std::swap(v[i], v[rnd() % (i + 1)]);
    MinHeap h(v);
    CHECK_EQ(h.size(), n);
    CHECK_EQ(h.data(), oracleHeapify(v));
    std::vector<int> sorted = v;
    std::sort(sorted.begin(), sorted.end());
    CHECK_EQ(drain(h), sorted);
  }
  std::vector<int> big(100000);
  for (int& x : big) x = (int)(rnd() % 1000000);
  MinHeap h(big);
  CHECK(isHeap(h.data()));
  CHECK_EQ((int)h.data().size(), 100000);
}

TEST(heap_sort_sorts) {
  for (int trial = 0; trial < 200; ++trial) {
    int n = (int)(rnd() % 100);
    std::vector<int> v(n);
    for (int& x : v) x = (int)(rnd() % 50) - 25;
    std::vector<int> expected = v;
    std::sort(expected.begin(), expected.end());
    heapSort(v);
    CHECK_EQ(v, expected);
  }
  std::vector<int> big(200000);
  for (int& x : big) x = (int)(rnd() % 1000000);
  std::vector<int> expected = big;
  std::sort(expected.begin(), expected.end());
  heapSort(big);
  CHECK(big == expected);
  std::vector<int> dups(200000);
  for (int i = 0; i < 200000; ++i) dups[i] = i % 3;
  expected = dups;
  std::sort(expected.begin(), expected.end());
  heapSort(dups);
  CHECK(dups == expected);
}

TEST(k_smallest) {
  std::vector<int> a = {5, 1, 4, 2, 3};
  CHECK_EQ(kSmallest(a, 3), (std::vector<int>{1, 2, 3}));
  CHECK_EQ(kSmallest(a, 0), (std::vector<int>{}));
  CHECK_EQ(kSmallest(a, -2), (std::vector<int>{}));
  CHECK_EQ(kSmallest(a, 5), (std::vector<int>{1, 2, 3, 4, 5}));
  CHECK_EQ(kSmallest(a, 50), (std::vector<int>{1, 2, 3, 4, 5}));
  CHECK_EQ(a, (std::vector<int>{5, 1, 4, 2, 3}));
  CHECK_EQ(kSmallest({}, 3), (std::vector<int>{}));
  CHECK_EQ(kSmallest({2, 2, 1, 2}, 3), (std::vector<int>{1, 2, 2}));
  std::vector<int> big(200000);
  for (int& x : big) x = (int)(rnd() % 1000000);
  std::vector<int> sorted = big;
  std::sort(sorted.begin(), sorted.end());
  CHECK_EQ(kSmallest(big, 10), std::vector<int>(sorted.begin(), sorted.begin() + 10));
}

TEST(big_workload_is_fast) {
  MinHeap h;
  const int n = 300000;
  for (int i = 0; i < n; ++i) h.push((int)(rnd() % 1000000));
  CHECK_EQ(h.size(), n);
  int last = -1;
  while (!h.empty()) {
    int t = h.top();
    CHECK(t >= last);
    last = t;
    h.pop();
  }
  for (int i = 0; i < n; ++i) {
    h.push((int)(rnd() % 1000));
    h.push((int)(rnd() % 1000));
    h.pop();
  }
  CHECK_EQ(h.size(), n);
}

ACADEMY_MAIN()
