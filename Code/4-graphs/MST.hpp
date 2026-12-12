#pragma once

#include <algorithm>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

using Edge = std::tuple<int, int, int>;
using WAdj = std::vector<std::vector<std::pair<int, int>>>;

class UnionFind {
  std::vector<int> parent_, size_;

 public:
  explicit UnionFind(int n) : parent_(n), size_(n, 1) {
    for (int i = 0; i < n; ++i) parent_[i] = i;
  }

  // The root of x's set, compressing the path on the way.
  int find(int x) {
    while (parent_[x] != x) {
      parent_[x] = parent_[parent_[x]];
      x = parent_[x];
    }
    return x;
  }

  // Join the sets of a and b, smaller under larger. False when they were already one set.
  bool unite(int a, int b) {
    int rootA = find(a);
    int rootB = find(b);
    if (rootA == rootB) return false;

    if (size_[rootA] < size_[rootB]) std::swap(rootA, rootB);
    parent_[rootB] = rootA;
    size_[rootA] += size_[rootB];

    return true;
  }
};

long long kruskal(int n, const std::vector<Edge>& edges) {
  if (n <= 1) return 0;

  std::vector<Edge> sortedEdges = edges;

  std::sort(sortedEdges.begin(), sortedEdges.end(), [](const auto& a, const auto& b) {
    if (std::get<2>(a) != std::get<2>(b)) return std::get<2>(a) < std::get<2>(b);
    if (std::get<0>(a) != std::get<0>(b)) return std::get<0>(a) < std::get<0>(b);
    return std::get<1>(a) < std::get<1>(b);
  });

  UnionFind uf(n);

  long long total{};
  int edgesTaken{};
  for (const auto& [u, v, w] : sortedEdges) {
    if (uf.unite(u, v)) {
      total += w;
      ++edgesTaken;
    }
  }
  return edgesTaken == n - 1 ? total : -1;
}

long long prim(int n, const WAdj& adj) {
  if (n <= 1) return 0;

  long long total{};
  int nodes{};  // Zero-initialize!
  std::vector<bool> visited(n, false);

  std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq{};
  pq.push({0, 0});  // weight, vertex

  while (!pq.empty() && nodes < n) {
    auto [weight, u] = pq.top();
    pq.pop();

    if (visited[u]) continue;
    visited[u] = true;
    total += weight;
    ++nodes;

    for (const auto& [v, w_uv] : adj[u]) {
      if (!visited[v]) pq.push({w_uv, v});
    }
  }

  return nodes == n ? total : -1;
}
