#include "academy_test.hpp"
#include <algorithm>
#include <vector>

#include "Sorting.hpp"

static unsigned g_seed = 20240607u;
static unsigned rnd() { g_seed = g_seed * 1664525u + 1013904223u; return g_seed >> 8; }

static std::vector<Item> randomItems(int n, int keyRange) {
  std::vector<Item> items(n);
  for (int i = 0; i < n; ++i) items[i] = {(int)(rnd() % (2 * keyRange + 1)) - keyRange, i};
  return items;
}

static int oracleLomuto(std::vector<int>& a, int lo, int hi) {
  int pivot = a[hi];
  int i = lo;
  for (int j = lo; j < hi; ++j) {
    if (a[j] < pivot) { std::swap(a[i], a[j]); ++i; }
  }
  std::swap(a[i], a[hi]);
  return i;
}

TEST(merge_sort_sorts) {
  const int sizes[] = {0, 1, 2, 3, 4, 7, 10, 100, 1000, 5000};
  for (int n : sizes) {
    std::vector<Item> items = randomItems(n, 50);
    mergeSort(items);
    CHECK_EQ((int)items.size(), n);
    std::vector<bool> seen(n, false);
    for (int i = 0; i < n; ++i) {
      if (i) CHECK(items[i - 1].key <= items[i].key);
      CHECK(items[i].id >= 0 && items[i].id < n && !seen[items[i].id]);
      seen[items[i].id] = true;
    }
  }
}

TEST(merge_sort_is_stable) {
  std::vector<Item> items = randomItems(5000, 4);
  std::vector<Item> expected = items;
  std::stable_sort(expected.begin(), expected.end(), [](const Item& x, const Item& y) { return x.key < y.key; });
  mergeSort(items);
  for (int i = 0; i < 5000; ++i) {
    CHECK_EQ(items[i].key, expected[i].key);
    CHECK_EQ(items[i].id, expected[i].id);
  }
  std::vector<Item> same(300);
  for (int i = 0; i < 300; ++i) same[i] = {5, i};
  mergeSort(same);
  for (int i = 0; i < 300; ++i) CHECK_EQ(same[i].id, i);
}

TEST(lomuto_matches_reference) {
  std::vector<int> a = {3, 8, 2, 5, 1, 4, 7, 6};
  CHECK_EQ(lomuto(a, 0, 7), 5);
  CHECK_EQ(a, (std::vector<int>{3, 2, 5, 1, 4, 6, 7, 8}));
  std::vector<int> b = {3, 2, 1};
  CHECK_EQ(lomuto(b, 0, 2), 0);
  CHECK_EQ(b, (std::vector<int>{1, 2, 3}));
  std::vector<int> c = {1, 2, 3};
  CHECK_EQ(lomuto(c, 0, 2), 2);
  CHECK_EQ(c, (std::vector<int>{1, 2, 3}));
  std::vector<int> d = {9, 4, 7};
  CHECK_EQ(lomuto(d, 1, 1), 1);
  CHECK_EQ(d, (std::vector<int>{9, 4, 7}));
  for (int trial = 0; trial < 300; ++trial) {
    int n = 1 + (int)(rnd() % 40);
    std::vector<int> x(n);
    for (int& v : x) v = (int)(rnd() % 15) - 5;
    int lo = (int)(rnd() % n);
    int hi = lo + (int)(rnd() % (n - lo));
    std::vector<int> y = x;
    int got = lomuto(x, lo, hi);
    int want = oracleLomuto(y, lo, hi);
    CHECK_EQ(got, want);
    CHECK_EQ(x, y);
  }
}

TEST(quick_sort_basic) {
  for (int trial = 0; trial < 300; ++trial) {
    int n = (int)(rnd() % 300);
    std::vector<int> x(n);
    for (int& v : x) v = (int)(rnd() % 200) - 100;
    std::vector<int> y = x;
    std::sort(y.begin(), y.end());
    quickSort(x);
    CHECK_EQ(x, y);
  }
  std::vector<int> empty;
  quickSort(empty);
  CHECK(empty.empty());
  std::vector<int> one = {5};
  quickSort(one);
  CHECK_EQ(one, (std::vector<int>{5}));
}

static void checkLarge(std::vector<int> x) {
  std::vector<int> y = x;
  std::sort(y.begin(), y.end());
  quickSort(x);
  CHECK(x == y);
}

TEST(quick_sort_adversarial_inputs) {
  const int n = 200000;
  std::vector<int> sorted(n), reversed(n), equal(n, 7), few(n), random(n);
  for (int i = 0; i < n; ++i) { sorted[i] = i; reversed[i] = n - i; few[i] = i % 5; random[i] = (int)(rnd() % 1000000); }
  checkLarge(sorted);
  checkLarge(reversed);
  checkLarge(equal);
  checkLarge(few);
  checkLarge(random);
}

TEST(lower_bound_cases) {
  CHECK_EQ(lowerBound({}, 5), 0);
  std::vector<int> a = {1, 3, 3, 3, 8};
  CHECK_EQ(lowerBound(a, 0), 0);
  CHECK_EQ(lowerBound(a, 1), 0);
  CHECK_EQ(lowerBound(a, 2), 1);
  CHECK_EQ(lowerBound(a, 3), 1);
  CHECK_EQ(lowerBound(a, 4), 4);
  CHECK_EQ(lowerBound(a, 8), 4);
  CHECK_EQ(lowerBound(a, 9), 5);
  std::vector<int> one = {4};
  CHECK_EQ(lowerBound(one, 4), 0);
  CHECK_EQ(lowerBound(one, 5), 1);
  CHECK_EQ(lowerBound(one, 3), 0);
  for (int trial = 0; trial < 100; ++trial) {
    int n = (int)(rnd() % 30);
    std::vector<int> v(n);
    for (int& x : v) x = (int)(rnd() % 12);
    std::sort(v.begin(), v.end());
    for (int x = -1; x <= 13; ++x) CHECK_EQ(lowerBound(v, x), (int)(std::lower_bound(v.begin(), v.end(), x) - v.begin()));
  }
}

TEST(upper_bound_and_duplicates) {
  CHECK_EQ(upperBound({}, 5), 0);
  std::vector<int> a = {1, 3, 3, 3, 8};
  CHECK_EQ(upperBound(a, 0), 0);
  CHECK_EQ(upperBound(a, 1), 1);
  CHECK_EQ(upperBound(a, 3), 4);
  CHECK_EQ(upperBound(a, 7), 4);
  CHECK_EQ(upperBound(a, 8), 5);
  CHECK_EQ(upperBound(a, 9), 5);
  CHECK_EQ(upperBound(a, 3) - lowerBound(a, 3), 3);
  std::vector<int> same(50, 6);
  CHECK_EQ(lowerBound(same, 6), 0);
  CHECK_EQ(upperBound(same, 6), 50);
  for (int trial = 0; trial < 100; ++trial) {
    int n = (int)(rnd() % 30);
    std::vector<int> v(n);
    for (int& x : v) x = (int)(rnd() % 12);
    std::sort(v.begin(), v.end());
    for (int x = -1; x <= 13; ++x) CHECK_EQ(upperBound(v, x), (int)(std::upper_bound(v.begin(), v.end(), x) - v.begin()));
  }
}

TEST(binary_search_is_logarithmic) {
  const int n = 1000000;
  std::vector<int> v(n);
  for (int i = 0; i < n; ++i) v[i] = 2 * i;
  long long sum = 0;
  for (int i = 0; i < n; ++i) {
    int x = (int)((long long)i * 7919 % 2000000);
    int lower = lowerBound(v, x);
    int upper = upperBound(v, x);
    if (lower != (x + 1) / 2 || upper != x / 2 + 1) throw academy::Failure{"wrong bound for " + std::to_string(x)};
    sum += lower;
  }
  CHECK(sum > 0);
}

ACADEMY_MAIN()
