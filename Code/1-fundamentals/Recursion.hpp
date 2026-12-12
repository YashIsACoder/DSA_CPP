#pragma once

#include <string>
#include <vector>
#include <algorithm>

struct Move {
  int from;
  int to;
};

long long fastPow(long long base, long long exp, long long mod) {
  if (mod == 1) return 0;
  if (exp == 0) return 1;

  base %= mod;
  if (base < 0) base += mod;

  long long half = fastPow(base, exp / 2, mod);
  auto res = (half * half) % mod;

  return (exp % 2 != 0) ? ((res*base) % mod): res;
}

void subsetsHelper(int idx, const std::vector<int>& items, std::vector<std::vector<int>>& res, std::vector<int>& curr) {
  if (idx == items.size()) {
    res.push_back(curr);
    return;
  }

  subsetsHelper(idx + 1, items, res, curr);
  curr.push_back(items[idx]);
  subsetsHelper(idx + 1, items, res, curr);
  curr.pop_back();
}

std::vector<std::vector<int>> subsets(const std::vector<int>& items) {
  std::vector<int> current{};
  std::vector<std::vector<int>> res{};
  subsetsHelper(0, items, res, current);
  return res;
}

void permuteHelper(int size, std::vector<std::string>& res, std::string& curr, std::string& letters, std::vector<bool>& visited) {
  if (size == letters.length()) {
    res.push_back(curr);
    return;
  }

  for (int i{}; i < letters.length(); ++i) {
    if (visited[i]) continue;
      
    curr.push_back(letters[i]);
    visited[i] = true;
    
    permuteHelper(size + 1, res, curr, letters, visited);
    
    visited[i] = false;
    curr.pop_back();
  }
}

std::vector<std::string> permutations(std::string letters) {
  std::sort(letters.begin(), letters.end());
  std::vector<bool> visited(letters.size(), false);

  std::string curr{};
  std::vector<std::string> res{};
  permuteHelper(0, res, curr, letters, visited);

  return res;
}

long long gridPaths(int rows, int cols) {
  if (rows <= 0 || cols <= 0) return 0;

  std::vector<std::vector<long long>> dp(rows + 1, std::vector<long long>(cols + 1, 0));

  for (int r = 1; r <= rows; ++r) {
      dp[r][1] = 1;
  }
  for (int c = 1; c <= cols; ++c) {
      dp[1][c] = 1;
  }

  // every turn is a new path
  for (int r = 2; r <= rows; ++r) {
      for (int c = 2; c <= cols; ++c) {
          dp[r][c] = dp[r - 1][c] + dp[r][c - 1];
      }
  }

  return dp[rows][cols];
}

void hanoi(int n, int from, int to, int via, std::vector<Move>& out) {
  if (n == 0) {
    return;
  }

  // Move n - 1 disks from 'from' to 'via' using 'to' as auxiliary
  hanoi(n - 1, from, via, to, out);

  // Record moving the nth disk from 'from' to 'to'
  out.push_back(Move{from, to});

  // Move n - 1 disks from 'via' to 'to' using 'from' as auxiliary
  hanoi(n - 1, via, to, from, out);
}
