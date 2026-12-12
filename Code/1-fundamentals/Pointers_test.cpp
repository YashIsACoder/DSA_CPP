#include "academy_test.hpp"
#include <vector>

#include "Pointers.hpp"

TEST(swap_values) {
  int a = 3, b = 9;
  swapRef(a, b);
  CHECK_EQ(a, 9);
  CHECK_EQ(b, 3);
  int v[2] = {-4, 8};
  swapRef(v[0], v[1]);
  CHECK_EQ(v[0], 8);
  CHECK_EQ(v[1], -4);
}

TEST(swap_same_variable) {
  int a = 5;
  swapRef(a, a);
  CHECK_EQ(a, 5);
}

TEST(find_first_present) {
  int v[] = {4, 8, 15, 8, 23};
  CHECK(findFirst(v, v + 5, 8) == v + 1);
  CHECK(findFirst(v, v + 5, 23) == v + 4);
  CHECK(findFirst(v, v + 5, 4) == v);
  *findFirst(v, v + 5, 15) = 99;
  CHECK_EQ(v[2], 99);
}

TEST(find_first_absent_returns_end) {
  int v[] = {1, 2, 3};
  CHECK(findFirst(v, v + 3, 9) == v + 3);
  CHECK(findFirst(v, v, 1) == v);
  CHECK(findFirst(v + 1, v + 2, 1) == v + 2);
}

TEST(reverse_range_even_odd_empty) {
  int even[] = {-1, 1, 2, 3, 4, -1};
  reverseRange(even + 1, even + 5);
  CHECK_EQ(std::vector<int>(even, even + 6), (std::vector<int>{-1, 4, 3, 2, 1, -1}));
  int odd[] = {9, 1, 2, 3, 9};
  reverseRange(odd + 1, odd + 4);
  CHECK_EQ(std::vector<int>(odd, odd + 5), (std::vector<int>{9, 3, 2, 1, 9}));
  int one[] = {7, 8, 9};
  reverseRange(one + 1, one + 2);
  reverseRange(one + 1, one + 1);
  reverseRange(one, one);
  CHECK_EQ(std::vector<int>(one, one + 3), (std::vector<int>{7, 8, 9}));
  std::vector<int> big(1001);
  for (int i = 0; i < 1001; ++i) big[i] = i;
  reverseRange(big.data(), big.data() + big.size());
  for (int i = 0; i < 1001; ++i) CHECK_EQ(big[i], 1000 - i);
}

TEST(count_equal) {
  const int v[] = {2, 7, 2, 2, 5, 7};
  CHECK_EQ(countEqual(v, v + 6, 2), 3);
  CHECK_EQ(countEqual(v, v + 6, 7), 2);
  CHECK_EQ(countEqual(v, v + 6, 9), 0);
  CHECK_EQ(countEqual(v, v, 2), 0);
  CHECK_EQ(countEqual(v + 1, v + 3, 2), 1);
}

TEST(chain_sum_and_empty) {
  Link c = {30, nullptr};
  Link b = {20, &c};
  Link a = {10, &b};
  CHECK_EQ(chainSum(&a), 60);
  CHECK_EQ(chainSum(&c), 30);
  CHECK_EQ(chainSum(nullptr), 0);
  Link neg = {-5, nullptr};
  Link pos = {5, &neg};
  CHECK_EQ(chainSum(&pos), 0);
}

TEST(chain_at_bounds) {
  Link c = {3, nullptr};
  Link b = {2, &c};
  Link a = {1, &b};
  CHECK(chainAt(&a, 0) == &a);
  CHECK(chainAt(&a, 1) == &b);
  CHECK(chainAt(&a, 2) == &c);
  CHECK(chainAt(&a, 3) == nullptr);
  CHECK(chainAt(&a, 100) == nullptr);
  CHECK(chainAt(&a, -1) == nullptr);
  CHECK(chainAt(nullptr, 0) == nullptr);
}

TEST(chain_find_prev) {
  Link d = {2, nullptr};
  Link c = {3, &d};
  Link b = {2, &c};
  Link a = {1, &b};
  CHECK(chainFindPrev(&a, 2) == &a);
  CHECK(chainFindPrev(&a, 3) == &b);
  CHECK(chainFindPrev(&a, 1) == nullptr);
  CHECK(chainFindPrev(&a, 9) == nullptr);
  CHECK(chainFindPrev(nullptr, 1) == nullptr);
  Link only = {4, nullptr};
  CHECK(chainFindPrev(&only, 4) == nullptr);
}

ACADEMY_MAIN()
