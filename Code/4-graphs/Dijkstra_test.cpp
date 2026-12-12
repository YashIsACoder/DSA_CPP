#include "academy_test.hpp"
#include <algorithm>
#include <climits>
#include <queue>
#include <random>
#include <utility>
#include <vector>
#include "Dijkstra.hpp"

using VL = std::vector<long long>;
using VI = std::vector<int>;

static void edge(WAdj& adj, int u, int v, int w, bool both = false) {
  adj[u].push_back({v, w});
  if (both) adj[v].push_back({u, w});
}
// Oracle: Bellman-Ford, which is slow but obviously right.
static VL bellman(int n, const WAdj& adj, int src) {
  VL d(n, LLONG_MAX);
  d[src] = 0;
  for (int pass = 0; pass < n; ++pass) {
    bool changed = false;
    for (int u = 0; u < n; ++u) {
      if (d[u] == LLONG_MAX) continue;
      for (auto [v, w] : adj[u]) if (d[u] + w < d[v]) { d[v] = d[u] + w; changed = true; }
    }
    if (!changed) break;
  }
  return d;
}
static long long cost(const WAdj& adj, const VI& path) {
  long long total = 0;
  for (size_t i = 0; i + 1 < path.size(); ++i) {
    long long best = LLONG_MAX;
    for (auto [v, w] : adj[path[i]]) if (v == path[i + 1]) best = std::min<long long>(best, w);
    if (best == LLONG_MAX) return -1;
    total += best;
  }
  return total;
}

TEST(classic_example) {
  WAdj adj(4);
  edge(adj, 0, 1, 2, true); edge(adj, 0, 2, 5, true); edge(adj, 1, 2, 1, true); edge(adj, 1, 3, 4, true); edge(adj, 2, 3, 1, true);
  CHECK_EQ(dijkstra(4, adj, 0), (VL{0, 2, 3, 4}));
  CHECK_EQ(dijkstra(4, adj, 3), (VL{4, 2, 1, 0}));
}

TEST(unreachable_is_llong_max) {
  WAdj adj(5);
  edge(adj, 0, 1, 3);
  edge(adj, 3, 4, 1, true);
  VL d = dijkstra(5, adj, 0);
  CHECK_EQ(d[0], 0LL);
  CHECK_EQ(d[1], 3LL);
  CHECK_EQ(d[2], LLONG_MAX);
  CHECK_EQ(d[3], LLONG_MAX);
  CHECK_EQ(d[4], LLONG_MAX);
}

TEST(zero_weights_and_parallel_edges) {
  WAdj adj(3);
  edge(adj, 0, 1, 7); edge(adj, 0, 1, 2); edge(adj, 0, 1, 9);
  edge(adj, 1, 2, 0);
  edge(adj, 2, 2, 5);   // self-loop
  CHECK_EQ(dijkstra(3, adj, 0), (VL{0, 2, 2}));
}

TEST(path_cost_matches_distance) {
  WAdj adj(6);
  edge(adj, 0, 1, 7, true); edge(adj, 0, 2, 9, true); edge(adj, 0, 5, 14, true); edge(adj, 1, 2, 10, true);
  edge(adj, 1, 3, 15, true); edge(adj, 2, 3, 11, true); edge(adj, 2, 5, 2, true); edge(adj, 3, 4, 6, true); edge(adj, 4, 5, 9, true);
  VL d = dijkstra(6, adj, 0);
  CHECK_EQ(d[4], 20LL);
  VI p = dijkstraPath(6, adj, 0, 4);
  CHECK_EQ(p, (VI{0, 2, 5, 4}));
  CHECK_EQ(cost(adj, p), 20LL);
  CHECK_EQ(dijkstraPath(6, adj, 3, 3), (VI{3}));
  WAdj iso(3);
  edge(iso, 0, 1, 1);
  CHECK(dijkstraPath(3, iso, 0, 2).empty());
  CHECK(dijkstraPath(3, iso, 1, 0).empty());
}

TEST(directed_asymmetry) {
  WAdj adj(3);
  edge(adj, 0, 1, 1); edge(adj, 1, 2, 1); edge(adj, 2, 0, 10);
  CHECK_EQ(dijkstra(3, adj, 0), (VL{0, 1, 2}));
  CHECK_EQ(dijkstra(3, adj, 2), (VL{10, 11, 0}));
}

TEST(greedy_bfs_would_be_wrong) {
  WAdj adj(4);
  edge(adj, 0, 3, 100);                       // one edge, expensive
  edge(adj, 0, 1, 1); edge(adj, 1, 2, 1); edge(adj, 2, 3, 1);   // three edges, cheap
  CHECK_EQ(dijkstra(4, adj, 0)[3], 3LL);
  CHECK_EQ(dijkstraPath(4, adj, 0, 3), (VI{0, 1, 2, 3}));
}

TEST(large_weights_need_long_long) {
  const int n = 50;
  WAdj adj(n);
  for (int i = 0; i + 1 < n; ++i) edge(adj, i, i + 1, 1000000000);
  VL d = dijkstra(n, adj, 0);
  CHECK_EQ(d[n - 1], 49LL * 1000000000LL);
}

TEST(random_against_bellman_oracle) {
  std::mt19937 rng(321);
  for (int round = 0; round < 80; ++round) {
    int n = 1 + (int)(rng() % 30);
    WAdj adj(n);
    int m = (int)(rng() % (n * 3 + 1));
    for (int i = 0; i < m; ++i) edge(adj, (int)(rng() % n), (int)(rng() % n), (int)(rng() % 20));
    int src = (int)(rng() % n);
    CHECK_EQ(dijkstra(n, adj, src), bellman(n, adj, src));
    int t = (int)(rng() % n);
    VI path = dijkstraPath(n, adj, src, t);
    VL d = dijkstra(n, adj, src);
    if (d[t] == LLONG_MAX) CHECK(path.empty());
    else { CHECK(!path.empty()); CHECK_EQ(path.front(), src); CHECK_EQ(path.back(), t); CHECK_EQ(cost(adj, path), d[t]); }
  }
}

TEST(big_sparse_graph_is_fast) {
  std::mt19937 rng(8);
  const int n = 200000, m = 1000000;
  WAdj adj(n);
  for (int i = 1; i < n; ++i) edge(adj, (int)(rng() % i), i, (int)(rng() % 1000) + 1, true);
  for (int i = n - 1; i < m; ++i) edge(adj, (int)(rng() % n), (int)(rng() % n), (int)(rng() % 1000) + 1, true);
  VL d = dijkstra(n, adj, 0);
  CHECK_EQ(d[0], 0LL);
  long long reach = 0;
  for (long long x : d) if (x != LLONG_MAX) ++reach;
  CHECK_EQ(reach, (long long)n);   // the first loop made it connected
  VI path = dijkstraPath(n, adj, 0, n - 1);
  CHECK(!path.empty());
  CHECK_EQ(cost(adj, path), d[n - 1]);
}

ACADEMY_MAIN()
