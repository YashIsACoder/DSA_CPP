#include "academy_test.hpp"
#include <algorithm>
#include <climits>
#include <random>
#include <tuple>
#include <vector>
#include "BellmanFord.hpp"

using VL = std::vector<long long>;
using Edges = std::vector<std::tuple<int, int, int>>;
const long long INF = LLONG_MAX;

TEST(negative_edge_no_cycle) {
  Edges e = {{0, 1, 4}, {0, 2, 5}, {1, 2, -3}, {2, 3, 3}};
  BFResult r = bellmanFord(4, e, 0);
  CHECK(!r.negativeCycle);
  CHECK_EQ(r.dist, (VL{0, 4, 1, 4}));
}

TEST(unreachable_stays_infinite) {
  Edges e = {{0, 1, 2}, {2, 3, -4}};
  BFResult r = bellmanFord(4, e, 0);
  CHECK(!r.negativeCycle);
  CHECK_EQ(r.dist, (VL{0, 2, INF, INF}));
}

TEST(negative_cycle_reachable) {
  Edges e = {{0, 1, 1}, {1, 2, 1}, {2, 3, -2}, {3, 1, 0}};   // 1->2->3->1 costs -1
  CHECK(bellmanFord(4, e, 0).negativeCycle);
  Edges self = {{0, 0, -1}};
  CHECK(bellmanFord(1, self, 0).negativeCycle);
  Edges tail = {{0, 1, 5}, {1, 2, -3}, {2, 1, 2}, {2, 3, 1}};   // cycle 1->2->1 costs -1, 3 hangs off it
  CHECK(bellmanFord(4, tail, 0).negativeCycle);
}

TEST(negative_cycle_unreachable_is_ignored) {
  Edges e = {{0, 1, 3}, {2, 3, -2}, {3, 2, 1}};   // the cycle 2<->3 costs -1 but 0 cannot reach it
  BFResult r = bellmanFord(4, e, 0);
  CHECK(!r.negativeCycle);
  CHECK_EQ(r.dist[0], 0LL);
  CHECK_EQ(r.dist[1], 3LL);
  CHECK_EQ(r.dist[2], INF);
  CHECK_EQ(r.dist[3], INF);
}

TEST(zero_weight_cycle_is_fine) {
  Edges e = {{0, 1, 2}, {1, 2, -2}, {2, 1, 2}, {2, 3, 7}};   // cycle 1->2->1 costs 0
  BFResult r = bellmanFord(4, e, 0);
  CHECK(!r.negativeCycle);
  CHECK_EQ(r.dist, (VL{0, 2, 0, 7}));
}

TEST(path_needing_all_v_minus_1_passes) {
  // The edges are listed against the direction of travel, so each pass can only advance one vertex.
  const int n = 60;
  Edges e;
  for (int i = n - 2; i >= 0; --i) e.push_back({i, i + 1, 1});
  BFResult r = bellmanFord(n, e, 0);
  CHECK(!r.negativeCycle);
  CHECK_EQ(r.dist[n - 1], (long long)(n - 1));
  CHECK_EQ(r.dist[n / 2], (long long)(n / 2));
}

TEST(dijkstra_would_fail_here) {
  Edges e = {{0, 1, 2}, {0, 2, 3}, {2, 1, -2}};   // true distance to 1 is 3 - 2 = 1
  BFResult r = bellmanFord(3, e, 0);
  CHECK(!r.negativeCycle);
  CHECK_EQ(r.dist, (VL{0, 1, 3}));
}

TEST(single_vertex_and_no_edges) {
  BFResult r = bellmanFord(1, {}, 0);
  CHECK(!r.negativeCycle);
  CHECK_EQ(r.dist, (VL{0}));
  BFResult q = bellmanFord(3, {}, 1);
  CHECK_EQ(q.dist, (VL{INF, 0, INF}));
}

TEST(random_against_floyd_oracle) {
  std::mt19937 rng(555);
  for (int round = 0; round < 120; ++round) {
    int n = 1 + (int)(rng() % 9);
    Edges e;
    int m = (int)(rng() % (n * 3 + 1));
    for (int i = 0; i < m; ++i) e.push_back({(int)(rng() % n), (int)(rng() % n), (int)(rng() % 13) - 3});
    // Floyd-Warshall with a cap, to learn which vertices are reachable and whether a reachable vertex lies on a negative cycle.
    std::vector<VL> d(n, VL(n, INF));
    for (int i = 0; i < n; ++i) d[i][i] = 0;
    for (auto& t : e) { int u = std::get<0>(t), v = std::get<1>(t); d[u][v] = std::min<long long>(d[u][v], std::get<2>(t)); }
    for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)
      if (d[i][k] != INF && d[k][j] != INF) d[i][j] = std::max(-1000000000LL, std::min(d[i][j], d[i][k] + d[k][j]));
    int src = (int)(rng() % n);
    bool cycle = false;
    for (int v = 0; v < n; ++v) if (d[src][v] != INF && d[v][v] < 0) cycle = true;
    BFResult r = bellmanFord(n, e, src);
    CHECK_EQ(r.negativeCycle, cycle);
    if (!cycle) for (int v = 0; v < n; ++v) CHECK_EQ(r.dist[v], d[src][v]);
  }
}

TEST(larger_graph_runs_in_time) {
  std::mt19937 rng(77);
  const int n = 2000, m = 20000;
  Edges e;
  for (int i = 0; i + 1 < n; ++i) e.push_back({i, i + 1, (int)(rng() % 10) + 1});
  while ((int)e.size() < m) {
    int u = (int)(rng() % n), v = (int)(rng() % n);
    if (u < v) e.push_back({u, v, (int)(rng() % 50) - 3});   // forward only: no cycles at all
  }
  BFResult r = bellmanFord(n, e, 0);
  CHECK(!r.negativeCycle);
  CHECK_EQ(r.dist[0], 0LL);
  // DAG oracle: relax in vertex order
  VL d(n, INF);
  d[0] = 0;
  std::vector<std::vector<std::pair<int, int>>> out(n);
  for (auto& t : e) out[std::get<0>(t)].push_back({std::get<1>(t), std::get<2>(t)});
  for (int u = 0; u < n; ++u) if (d[u] != INF) for (auto [v, w] : out[u]) d[v] = std::min(d[v], d[u] + w);
  CHECK_EQ(r.dist, d);
}

ACADEMY_MAIN()
