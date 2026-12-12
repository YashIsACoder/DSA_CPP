#include "academy_test.hpp"
#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>
#include "QuickSelect.hpp"

using VI = std::vector<int>;

static int oracle(VI a, int k) { std::sort(a.begin(), a.end()); return a[k]; }

TEST(small_examples) {
  VI a = {9, 4, 7, 1, 8, 2, 6};
  CHECK_EQ(quickselect(a, 0), 1);
  a = {9, 4, 7, 1, 8, 2, 6};
  CHECK_EQ(quickselect(a, 3), 6);
  a = {9, 4, 7, 1, 8, 2, 6};
  CHECK_EQ(quickselect(a, 6), 9);
  CHECK_EQ(kthLargest({3, 2, 1, 5, 6, 4}, 2), 5);
  CHECK_EQ(kthLargest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4), 4);
}

TEST(k_bounds_throw) {
  VI a = {1, 2, 3};
  CHECK_THROWS(quickselect(a, 3), std::out_of_range);
  CHECK_THROWS(quickselect(a, -1), std::out_of_range);
  VI e;
  CHECK_THROWS(quickselect(e, 0), std::out_of_range);
  CHECK_THROWS(kthLargest({1, 2, 3}, 0), std::out_of_range);
  CHECK_THROWS(kthLargest({1, 2, 3}, 4), std::out_of_range);
}

TEST(duplicates) {
  VI a = {5, 5, 5, 1, 1, 9, 9, 5};
  for (int k = 0; k < 8; ++k) { VI b = a; CHECK_EQ(quickselect(b, k), oracle(a, k)); }
  VI same(100, 7);
  CHECK_EQ(quickselect(same, 50), 7);
}

TEST(single_and_pair) {
  VI one = {42};
  CHECK_EQ(quickselect(one, 0), 42);
  VI two = {9, 3};
  CHECK_EQ(quickselect(two, 0), 3);
  two = {9, 3};
  CHECK_EQ(quickselect(two, 1), 9);
  CHECK_EQ(kthLargest({1}, 1), 1);
}

TEST(random_against_sorted_oracle) {
  std::mt19937 rng(606);
  for (int round = 0; round < 400; ++round) {
    int n = 1 + (int)(rng() % 60);
    VI a(n);
    for (int& x : a) x = (int)(rng() % 25) - 10;
    int k = (int)(rng() % n);
    VI b = a;
    CHECK_EQ(quickselect(b, k), oracle(a, k));
    CHECK_EQ(kthLargest(a, k + 1), oracle(a, n - 1 - k));
  }
}

TEST(kth_largest_leaves_input_alone) {
  VI a = {4, 8, 1, 9, 2};
  VI copy = a;
  kthLargest(a, 2);
  CHECK_EQ(a, copy);
}

static VI sortedAscending(int n) { VI a(n); for (int i = 0; i < n; ++i) a[i] = i; return a; }

TEST(sorted_ascending_million) {
  VI a = sortedAscending(1000000);
  CHECK_EQ(quickselect(a, 500000), 500000);
}

TEST(sorted_descending_million) {
  VI a = sortedAscending(1000000);
  std::reverse(a.begin(), a.end());
  CHECK_EQ(quickselect(a, 123456), 123456);
}

TEST(all_equal_million) {
  VI a(1000000, 3);
  CHECK_EQ(quickselect(a, 777), 3);
  VI b(1000000, 3);
  b[10] = 1; b[20] = 9;
  CHECK_EQ(kthLargest(b, 1), 9);
}

TEST(random_million) {
  std::mt19937 rng(1);
  VI a(1000000);
  for (int& x : a) x = (int)(rng() % 1000000000);
  VI copy = a;
  int got = quickselect(a, 250000);
  std::nth_element(copy.begin(), copy.begin() + 250000, copy.end());
  CHECK_EQ(got, copy[250000]);
}

ACADEMY_MAIN()
