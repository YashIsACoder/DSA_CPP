#pragma once

#include <algorithm>
#include <climits>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

using WAdj = std::vector<std::vector<std::pair<int, int>>>;

struct State {
  long long dist;
  int u;
  bool operator>(const State& other) const {
      return dist > other.dist;
  }
};

// Fill dist (LLONG_MAX = unreachable) and parent (-1 = none) for every vertex, starting from src.
void shortestPaths(int n, const WAdj& adj, int src, std::vector<long long>& dist, std::vector<int>& parent) {
  dist.assign(n, LLONG_MAX);
  parent.assign(n, -1);

  std::priority_queue<State, std::vector<State>, std::greater<State>> pq{};
  dist[src] = 0;
  pq.push({0, src});

  while (!pq.empty()) {
      auto [d, u] = pq.top();
      pq.pop();
      if (d > dist[u]) continue;

      for (const auto& [v, w] : adj[u]) {
          long long nd = dist[u] + w;
          if (nd < dist[v]) {
              dist[v] = nd;
              parent[v] = u;
              pq.push({dist[v], v});
          }
      }
  }
}

std::vector<long long> dijkstra(int n, const WAdj& adj, int src) {
  std::vector<int> parent{};
  std::vector<long long> dist{};
  shortestPaths(n, adj, src, dist, parent);
  return dist;
}

std::vector<int> dijkstraPath(int n, const WAdj& adj, int s, int t) {
  std::vector<int> parent{};
  std::vector<long long> dist{};
  shortestPaths(n, adj, s, dist, parent);

  if (dist[t] == LLONG_MAX) return {};

  std::vector<int> path{};
  int v = t;
  while (v != -1) {
      path.push_back(v);
      v = parent[v];
  }
  std::reverse(path.begin(), path.end());
  return path;
}
