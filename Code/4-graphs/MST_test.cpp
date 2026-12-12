#include "academy_test.hpp"
#include <algorithm>
#include <numeric>
#include <random>
#include <tuple>
#include <utility>
#include <vector>
#include "MST.hpp"

// The harness's own oracle: Kruskal with a throwaway DSU.
static long long oracle(int n, std::vector<Edge> edges) {
  std::sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return std::get<2>(a) < std::get<2>(b); });
  std::vector<int> p(n);
  std::iota(p.begin(), p.end(), 0);
  auto find = [&](int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; };
  long long total = 0;
  int taken = 0;
  for (auto& e : edges) {
    int a = find(std::get<0>(e)), b = find(std::get<1>(e));
    if (a == b) continue;
    p[a] = b;
    total += std::get<2>(e);
    ++taken;
  }
  return taken == std::max(0, n - 1) ? total : -1;
}
static WAdj toAdj(int n, const std::vector<Edge>& edges) {
  WAdj adj(n);
  for (auto& e : edges) {
    int u = std::get<0>(e), v = std::get<1>(e), w = std::get<2>(e);
    adj[u].push_back({v, w});
    if (u != v) adj[v].push_back({u, w});
    else adj[u].push_back({v, w});
  }
  return adj;
}
static void both(int n, const std::vector<Edge>& edges, long long expected) {
  CHECK_EQ(kruskal(n, edges), expected);
  CHECK_EQ(prim(n, toAdj(n, edges)), expected);
}

TEST(textbook_example_both_algorithms) {
  both(4, {Edge{0, 1, 1}, Edge{1, 2, 2}, Edge{0, 2, 3}, Edge{2, 3, 4}, Edge{1, 3, 5}}, 7);
  both(5, {Edge{0, 1, 2}, Edge{0, 3, 6}, Edge{1, 2, 3}, Edge{1, 3, 8}, Edge{1, 4, 5}, Edge{2, 4, 7}, Edge{3, 4, 9}}, 16);
}

TEST(disconnected_returns_minus_one) {
  both(4, {Edge{0, 1, 1}, Edge{2, 3, 1}}, -1);
  both(3, {}, -1);
  both(5, {Edge{0, 1, 1}, Edge{1, 2, 1}, Edge{2, 0, 1}}, -1);   // vertices 3 and 4 are isolated
}

TEST(tiny_graphs) {
  both(0, {}, 0);
  both(1, {}, 0);
  both(2, {Edge{0, 1, 9}}, 9);
}

TEST(parallel_edges_and_self_loops) {
  both(3, {Edge{0, 1, 5}, Edge{0, 1, 2}, Edge{1, 1, 1}, Edge{1, 2, 4}, Edge{1, 2, 3}, Edge{0, 0, 0}}, 5);
}

TEST(negative_weights) {
  both(4, {Edge{0, 1, -3}, Edge{1, 2, -1}, Edge{0, 2, 4}, Edge{2, 3, 2}, Edge{1, 3, -5}}, -9);
}

TEST(ties_compare_totals) {
  both(4, {Edge{0, 1, 1}, Edge{1, 2, 1}, Edge{2, 3, 1}, Edge{3, 0, 1}, Edge{0, 2, 1}}, 3);
}

TEST(large_weights_need_long_long) {
  std::vector<Edge> edges;
  const int n = 6;
  for (int i = 0; i + 1 < n; ++i) edges.push_back(Edge{i, i + 1, 2000000000});
  both(n, edges, 5LL * 2000000000LL);
}

TEST(random_graphs_against_oracle) {
  std::mt19937 rng(424242);
  for (int round = 0; round < 60; ++round) {
    int n = 2 + (int)(rng() % 25);
    int m = (int)(rng() % (n * 3));
    std::vector<Edge> edges;
    for (int i = 0; i < m; ++i) edges.push_back(Edge{(int)(rng() % n), (int)(rng() % n), (int)(rng() % 41) - 10});
    long long expected = oracle(n, edges);
    CHECK_EQ(kruskal(n, edges), expected);
    CHECK_EQ(prim(n, toAdj(n, edges)), expected);
  }
}

TEST(big_sparse_graph_is_fast) {
  std::mt19937 rng(9);
  const int n = 100000, m = 400000;
  std::vector<Edge> edges;
  for (int i = 1; i < n; ++i) edges.push_back(Edge{(int)(rng() % i), i, (int)(rng() % 1000000000)});   // a random tree: connected
  while ((int)edges.size() < m) edges.push_back(Edge{(int)(rng() % n), (int)(rng() % n), (int)(rng() % 1000000000)});
  long long expected = oracle(n, edges);
  CHECK(expected > 0);
  CHECK_EQ(kruskal(n, edges), expected);
  CHECK_EQ(prim(n, toAdj(n, edges)), expected);
}

ACADEMY_MAIN()
