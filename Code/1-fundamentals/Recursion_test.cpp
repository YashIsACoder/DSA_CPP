#include "academy_test.hpp"
#include <algorithm>
#include <set>
#include <string>
#include <vector>

#include "Recursion.hpp"

static long long oraclePow(long long base, long long exp, long long mod) {
  long long result = 1 % mod;
  base %= mod;
  while (exp > 0) {
    if (exp & 1) result = result * base % mod;
    base = base * base % mod;
    exp >>= 1;
  }
  return result;
}

TEST(fast_pow_small) {
  CHECK_EQ(fastPow(2, 10, 1000), 24);
  CHECK_EQ(fastPow(3, 4, 100), 81);
  CHECK_EQ(fastPow(5, 3, 13), 8);
  CHECK_EQ(fastPow(7, 1, 100), 7);
  CHECK_EQ(fastPow(10, 9, 1000000007LL), oraclePow(10, 9, 1000000007LL));
}

TEST(fast_pow_edge_cases) {
  CHECK_EQ(fastPow(5, 0, 13), 1);
  CHECK_EQ(fastPow(0, 0, 13), 1);
  CHECK_EQ(fastPow(0, 5, 13), 0);
  CHECK_EQ(fastPow(9, 4, 1), 0);
  CHECK_EQ(fastPow(5, 0, 1), 0);
  CHECK_EQ(fastPow(20, 3, 7), oraclePow(20, 3, 7));
  CHECK_EQ(fastPow(1000000013LL, 2, 7), oraclePow(1000000013LL, 2, 7));
}

TEST(fast_pow_huge_exponent) {
  const long long mod = 1000000007LL;
  CHECK_EQ(fastPow(2, 1000000000000000000LL, mod), oraclePow(2, 1000000000000000000LL, mod));
  CHECK_EQ(fastPow(1000000006LL, 999999999999999999LL, mod), oraclePow(1000000006LL, 999999999999999999LL, mod));
  CHECK_EQ(fastPow(123456789, 987654321987654321LL, 998244353LL), oraclePow(123456789, 987654321987654321LL, 998244353LL));
}

TEST(subsets_order_matches_exclude_first_dfs) {
  std::vector<std::vector<int>> expected = {{}, {3}, {2}, {2, 3}, {1}, {1, 3}, {1, 2}, {1, 2, 3}};
  CHECK_EQ(subsets({1, 2, 3}), expected);
  std::vector<std::vector<int>> two = {{}, {9}, {5}, {5, 9}};
  CHECK_EQ(subsets({5, 9}), two);
}

TEST(subsets_count_and_empty) {
  std::vector<std::vector<int>> onlyEmpty = {{}};
  CHECK_EQ(subsets({}), onlyEmpty);
  std::vector<int> items;
  for (int i = 0; i < 10; ++i) items.push_back(i * 3);
  std::vector<std::vector<int>> all = subsets(items);
  CHECK_EQ(all.size(), (std::size_t)1024);
  std::set<std::vector<int>> distinct(all.begin(), all.end());
  CHECK_EQ(distinct.size(), (std::size_t)1024);
  for (const auto& subset : all) CHECK(std::is_sorted(subset.begin(), subset.end()));
}

TEST(permutations_lexicographic) {
  std::vector<std::string> abc = {"abc", "acb", "bac", "bca", "cab", "cba"};
  CHECK_EQ(permutations("abc"), abc);
  CHECK_EQ(permutations("cba"), abc);
  CHECK_EQ(permutations("bca"), abc);
  std::vector<std::string> single = {"x"};
  CHECK_EQ(permutations("x"), single);
  std::vector<std::string> empty = {""};
  CHECK_EQ(permutations(""), empty);
  std::vector<std::string> five = permutations("edcba");
  CHECK_EQ(five.size(), (std::size_t)120);
  CHECK_EQ(five.front(), std::string("abcde"));
  CHECK_EQ(five.back(), std::string("edcba"));
  CHECK(std::is_sorted(five.begin(), five.end()));
  std::set<std::string> distinct(five.begin(), five.end());
  CHECK_EQ(distinct.size(), (std::size_t)120);
}

TEST(hanoi_valid_and_minimal) {
  const int layouts[][3] = {{1, 3, 2}, {3, 2, 1}, {2, 1, 3}};
  for (const auto& layout : layouts) {
    for (int n = 0; n <= 12; ++n) {
      std::vector<Move> moves;
      hanoi(n, layout[0], layout[1], layout[2], moves);
      CHECK_EQ(moves.size(), (std::size_t)((1u << n) - 1));
      std::vector<int> peg[4];
      for (int d = n; d >= 1; --d) peg[layout[0]].push_back(d);
      for (const Move& m : moves) {
        CHECK(m.from >= 1 && m.from <= 3 && m.to >= 1 && m.to <= 3 && m.from != m.to);
        CHECK(!peg[m.from].empty());
        int disk = peg[m.from].back();
        CHECK(peg[m.to].empty() || peg[m.to].back() > disk);
        peg[m.from].pop_back();
        peg[m.to].push_back(disk);
      }
      CHECK_EQ(peg[layout[1]].size(), (std::size_t)n);
      CHECK(peg[layout[0]].empty() && peg[layout[2]].empty());
    }
  }
}

TEST(grid_paths) {
  CHECK_EQ(gridPaths(1, 1), 1);
  CHECK_EQ(gridPaths(1, 9), 1);
  CHECK_EQ(gridPaths(7, 1), 1);
  CHECK_EQ(gridPaths(2, 2), 2);
  CHECK_EQ(gridPaths(3, 3), 6);
  CHECK_EQ(gridPaths(3, 7), 28);
  CHECK_EQ(gridPaths(10, 10), 48620);
  CHECK_EQ(gridPaths(18, 18), 2333606220LL);
  CHECK_EQ(gridPaths(18, 18), 2333606220LL);
}

ACADEMY_MAIN()
