#include "academy_test.hpp"
#include <algorithm>
#include <random>
#include <vector>
#include "BFS.hpp"

using VI = std::vector<int>;
using G = std::vector<std::vector<int>>;

static bool validPath(const G& g, const VI& path, int s, int t) {
  if (path.empty() || path.front() != s || path.back() != t) return false;
  for (size_t i = 0; i + 1 < path.size(); ++i) {
    const VI& out = g[path[i]];
    if (std::find(out.begin(), out.end(), path[i + 1]) == out.end()) return false;
  }
  return true;
}

TEST(bfs_order_by_rings) {
  G g = {{1, 2}, {3}, {3, 4}, {5}, {5}, {}};
  CHECK_EQ(bfsOrder(g, 0), (VI{0, 1, 2, 3, 4, 5}));
  G h = {{2, 1}, {0, 3}, {0, 3}, {1, 2}};
  CHECK_EQ(bfsOrder(h, 0), (VI{0, 2, 1, 3}));
  G single = {{}};
  CHECK_EQ(bfsOrder(single, 0), (VI{0}));
}

TEST(bfs_marks_on_enqueue) {
  // A vertex reachable from many ring-1 vertices must appear exactly once.
  G g(12);
  for (int i = 1; i <= 10; ++i) { g[0].push_back(i); g[i].push_back(11); }
  VI order = bfsOrder(g, 0);
  CHECK_EQ(order.size(), (size_t)12);
  CHECK_EQ(order.back(), 11);
}

TEST(distances_and_unreachable) {
  G g = {{1}, {2}, {}, {0}, {}};   // 0->1->2, 3->0, 4 alone
  CHECK_EQ(shortestDistances(g, 0), (VI{0, 1, 2, -1, -1}));
  CHECK_EQ(shortestDistances(g, 3), (VI{1, 2, 3, 0, -1}));
  CHECK_EQ(shortestDistances(g, 4), (VI{-1, -1, -1, -1, 0}));
}

TEST(shortest_path_is_valid_and_shortest) {
  G g = {{1, 2}, {3}, {3, 4}, {5}, {5}, {}};
  VI p = shortestPath(g, 0, 5);
  CHECK(validPath(g, p, 0, 5));
  CHECK_EQ(p.size(), (size_t)4);
  G shortcut = {{1, 3}, {2}, {3}, {}};     // 0->3 directly beats 0->1->2->3
  CHECK_EQ(shortestPath(shortcut, 0, 3), (VI{0, 3}));
}

TEST(path_to_self_and_to_unreachable) {
  G g = {{1}, {}, {}};
  CHECK_EQ(shortestPath(g, 0, 0), (VI{0}));
  CHECK(shortestPath(g, 0, 2).empty());
  CHECK(shortestPath(g, 1, 0).empty());
}

TEST(directed_graph) {
  G g = {{1}, {2}, {0, 3}, {}};
  CHECK_EQ(shortestDistances(g, 3), (VI{-1, -1, -1, 0}));
  CHECK_EQ(shortestDistances(g, 1), (VI{2, 0, 1, 2}));
}

TEST(grid_graph) {
  const int R = 40, C = 40;
  G g(R * C);
  for (int r = 0; r < R; ++r)
    for (int c = 0; c < C; ++c) {
      int u = r * C + c;
      if (r + 1 < R) { g[u].push_back(u + C); g[u + C].push_back(u); }
      if (c + 1 < C) { g[u].push_back(u + 1); g[u + 1].push_back(u); }
    }
  VI d = shortestDistances(g, 0);
  CHECK_EQ(d[R * C - 1], (R - 1) + (C - 1));
  VI p = shortestPath(g, 0, R * C - 1);
  CHECK(validPath(g, p, 0, R * C - 1));
  CHECK_EQ(p.size(), (size_t)(R - 1 + C - 1 + 1));
}

TEST(long_chain_is_linear) {
  const int n = 200000;
  G g(n);
  for (int i = 0; i + 1 < n; ++i) { g[i].push_back(i + 1); g[i + 1].push_back(i); }
  VI d = shortestDistances(g, 0);
  CHECK_EQ(d[n - 1], n - 1);
  VI order = bfsOrder(g, 0);
  CHECK_EQ(order.size(), (size_t)n);
  VI p = shortestPath(g, 0, n - 1);
  CHECK_EQ(p.size(), (size_t)n);
}

TEST(dense_graph_queue_stays_small) {
  // 1500 vertices, every pair connected: E is about 1.1 million. Marking on dequeue would enqueue about E vertices.
  const int n = 1500;
  G g(n);
  for (int u = 0; u < n; ++u)
    for (int v = 0; v < n; ++v) if (u != v) g[u].push_back(v);
  VI d = shortestDistances(g, 0);
  for (int v = 1; v < n; ++v) CHECK_EQ(d[v], 1);
  CHECK_EQ(bfsOrder(g, 7).size(), (size_t)n);
}

ACADEMY_MAIN()
