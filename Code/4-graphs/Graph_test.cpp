#include "academy_test.hpp"
#include <stdexcept>
#include <utility>
#include <vector>
#include "Graph.hpp"

using P = std::pair<int, int>;
using VP = std::vector<P>;

TEST(directed_edges_go_one_way) {
  Graph g(4, true);
  CHECK(g.addEdge(0, 1));
  CHECK(g.addEdge(1, 2));
  CHECK(g.hasEdge(0, 1));
  CHECK(!g.hasEdge(1, 0));
  CHECK(g.neighbors(1).size() == 1);
  CHECK(g.neighbors(2).empty());
  CHECK_EQ(g.edgeCount(), 2);
}

TEST(undirected_edges_go_both_ways) {
  Graph g(4, false);
  CHECK(g.addEdge(0, 1, 5));
  CHECK(g.hasEdge(0, 1));
  CHECK(g.hasEdge(1, 0));
  CHECK_EQ(g.neighbors(0), (VP{{1, 5}}));
  CHECK_EQ(g.neighbors(1), (VP{{0, 5}}));
}

TEST(undirected_edge_counts_once) {
  Graph g(5, false);
  g.addEdge(0, 1);
  g.addEdge(1, 2);
  g.addEdge(2, 3);
  CHECK_EQ(g.edgeCount(), 3);
  g.removeEdge(1, 2);
  CHECK_EQ(g.edgeCount(), 2);
  CHECK_EQ(g.vertexCount(), 5);
}

TEST(neighbors_keep_insertion_order_and_weights) {
  Graph g(5, true);
  g.addEdge(0, 3, 30);
  g.addEdge(0, 1, 10);
  g.addEdge(0, 4, 40);
  g.addEdge(0, 2, 20);
  CHECK_EQ(g.neighbors(0), (VP{{3, 30}, {1, 10}, {4, 40}, {2, 20}}));
}

TEST(duplicates_and_self_loops_rejected) {
  Graph g(3, false);
  CHECK(g.addEdge(0, 1, 4));
  CHECK(!g.addEdge(0, 1, 9));
  CHECK(!g.addEdge(1, 0, 9));   // the same undirected edge
  CHECK(!g.addEdge(2, 2));
  CHECK_EQ(g.edgeCount(), 1);
  CHECK_EQ(g.neighbors(0), (VP{{1, 4}}));
  Graph d(3, true);
  CHECK(d.addEdge(0, 1));
  CHECK(d.addEdge(1, 0));       // the reverse is a different directed edge
  CHECK(!d.addEdge(0, 1));
  CHECK_EQ(d.edgeCount(), 2);
}

TEST(remove_edge) {
  Graph g(4, false);
  g.addEdge(0, 1, 1);
  g.addEdge(0, 2, 2);
  g.addEdge(0, 3, 3);
  CHECK(g.removeEdge(2, 0));    // given from the other end
  CHECK(!g.hasEdge(0, 2));
  CHECK(!g.hasEdge(2, 0));
  CHECK_EQ(g.neighbors(0), (VP{{1, 1}, {3, 3}}));   // order of the rest is kept
  CHECK(!g.removeEdge(0, 2));
  CHECK_EQ(g.edgeCount(), 2);
  Graph d(3, true);
  d.addEdge(0, 1);
  d.addEdge(1, 0);
  CHECK(d.removeEdge(0, 1));
  CHECK(d.hasEdge(1, 0));
  CHECK(!d.removeEdge(0, 1));
}

TEST(degree) {
  Graph g(4, false);
  g.addEdge(0, 1);
  g.addEdge(0, 2);
  g.addEdge(0, 3);
  CHECK_EQ(g.degree(0), 3);
  CHECK_EQ(g.degree(2), 1);
  Graph d(3, true);
  d.addEdge(0, 1);
  d.addEdge(0, 2);
  CHECK_EQ(d.degree(0), 2);
  CHECK_EQ(d.degree(1), 0);
}

TEST(bad_vertex_throws) {
  Graph g(3, false);
  CHECK_THROWS(g.addEdge(0, 3), std::out_of_range);
  CHECK_THROWS(g.addEdge(-1, 1), std::out_of_range);
  CHECK_EQ(g.edgeCount(), 0);
}

TEST(empty_graph) {
  Graph g(0, true);
  CHECK_EQ(g.vertexCount(), 0);
  CHECK_EQ(g.edgeCount(), 0);
  Graph h(1, false);
  CHECK(h.neighbors(0).empty());
  CHECK_EQ(h.degree(0), 0);
}

TEST(large_sparse_graph_is_not_a_matrix) {
  const int n = 200000;
  Graph g(n, false);
  for (int i = 0; i + 1 < n; ++i) g.addEdge(i, i + 1, i % 7 + 1);
  for (int i = 0; i + 2 < n; i += 2) g.addEdge(i, i + 2, 3);
  CHECK_EQ(g.vertexCount(), n);
  CHECK(g.hasEdge(n - 2, n - 1));
  CHECK(g.degree(100) >= 2);
  CHECK_EQ(g.edgeCount(), (n - 1) + (n - 2 + 1) / 2);
}

ACADEMY_MAIN()
