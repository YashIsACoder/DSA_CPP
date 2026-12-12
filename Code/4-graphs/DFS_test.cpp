#include "academy_test.hpp"
#include <random>
#include <vector>
#include "DFS.hpp"

using VI = std::vector<int>;
using G = std::vector<std::vector<int>>;

static G undirected(int n, const std::vector<std::pair<int, int>>& edges) {
  G g(n);
  for (auto& e : edges) { g[e.first].push_back(e.second); g[e.second].push_back(e.first); }
  return g;
}

TEST(dfs_order_follows_list_order) {
  G g = {{1, 2}, {3}, {3}, {}};
  CHECK_EQ(dfsOrder(g, 0), (VI{0, 1, 3, 2}));
  G h = {{2, 1}, {0}, {1, 0}};
  CHECK_EQ(dfsOrder(h, 0), (VI{0, 2, 1}));
  G tree = {{1, 2}, {3, 4}, {5}, {}, {}, {}};
  CHECK_EQ(dfsOrder(tree, 0), (VI{0, 1, 3, 4, 2, 5}));
}

TEST(dfs_ignores_unreachable) {
  G g = {{1}, {0}, {3}, {2}};
  CHECK_EQ(dfsOrder(g, 2), (VI{2, 3}));
  CHECK_EQ(dfsOrder(g, 0), (VI{0, 1}));
  G single = {{}};
  CHECK_EQ(dfsOrder(single, 0), (VI{0}));
}

TEST(dfs_handles_cycles_without_looping) {
  G g = undirected(4, {{0, 1}, {1, 2}, {2, 0}, {2, 3}});
  CHECK_EQ(dfsOrder(g, 0), (VI{0, 1, 2, 3}));
  G loop = {{0, 1}, {0}};
  CHECK_EQ(dfsOrder(loop, 0), (VI{0, 1}));
}

TEST(has_path) {
  G g = {{1}, {2}, {}, {0}};       // 0->1->2, 3->0
  CHECK(hasPath(g, 0, 2));
  CHECK(hasPath(g, 3, 2));
  CHECK(!hasPath(g, 2, 0));        // directed
  CHECK(!hasPath(g, 0, 3));
  CHECK(hasPath(g, 1, 1));
}

TEST(count_components) {
  CHECK_EQ(countComponents(G{}), 0);
  CHECK_EQ(countComponents(G{{}}), 1);
  CHECK_EQ(countComponents(G{{}, {}, {}}), 3);
  CHECK_EQ(countComponents(undirected(6, {{0, 1}, {1, 2}, {3, 4}})), 3);   // {0,1,2} {3,4} {5}
  CHECK_EQ(countComponents(undirected(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}})), 1);
}

TEST(directed_cycle_detected) {
  CHECK(hasCycleDirected(G{{1}, {2}, {0}}));
  CHECK(hasCycleDirected(G{{0}}));                      // self-loop
  CHECK(hasCycleDirected(G{{1}, {2}, {3}, {1}}));       // cycle not through the start
  CHECK(!hasCycleDirected(G{{1}, {2}, {}}));
  CHECK(!hasCycleDirected(G{}));
}

TEST(diamond_is_not_a_cycle) {
  CHECK(!hasCycleDirected(G{{1, 2}, {3}, {3}, {}}));
  CHECK(!hasCycleDirected(G{{1, 2, 3}, {2, 3}, {3}, {}}));   // many converging paths
}

TEST(cycle_not_reachable_from_zero) {
  CHECK(hasCycleDirected(G{{}, {2}, {1}}));    // 0 is isolated; the cycle is 1<->2
  CHECK(hasCycleDirected(G{{1}, {}, {3}, {2}}));
}

TEST(long_path_graph) {
  const int n = 20000;
  G g(n);
  for (int i = 0; i + 1 < n; ++i) g[i].push_back(i + 1);
  VI order = dfsOrder(g, 0);
  CHECK_EQ(order.size(), (size_t)n);
  CHECK_EQ(order.back(), n - 1);
  CHECK(hasPath(g, 0, n - 1));
  CHECK(!hasCycleDirected(g));
  g[n - 1].push_back(0);
  CHECK(hasCycleDirected(g));
}

TEST(big_random_graph) {
  std::mt19937 rng(11);
  const int n = 50000;
  std::vector<std::pair<int, int>> edges;
  for (int i = 0; i < 40000; ++i) edges.push_back({(int)(rng() % 25000), (int)(rng() % 25000)});   // only the first half is wired
  G g = undirected(n, edges);
  VI parent(n);
  for (int i = 0; i < n; ++i) parent[i] = i;
  auto find = [&](int x) { while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; } return x; };
  int expected = n;
  for (auto& e : edges) { int a = find(e.first), b = find(e.second); if (a != b) { parent[a] = b; --expected; } }
  CHECK_EQ(countComponents(g), expected);
  CHECK(!hasPath(g, 0, 40000));   // vertices 25000.. are isolated
  VI order = dfsOrder(g, 0);
  size_t reach = 0;
  for (int v = 0; v < n; ++v) if (find(v) == find(0)) ++reach;
  CHECK_EQ(order.size(), reach);
}

ACADEMY_MAIN()
