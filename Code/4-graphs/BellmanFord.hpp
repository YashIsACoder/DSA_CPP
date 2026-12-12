#pragma once

#include <climits>
#include <tuple>
#include <vector>

using Edge = std::tuple<int, int, int>;  // (from, to, weight)

struct BFResult {
  std::vector<long long> dist;
  bool negativeCycle;
};

// One pass over every edge in order. Skip edges out of an unreachable vertex (LLONG_MAX).
// Report whether any distance improved.
bool relaxAll(std::vector<long long>& dist, const std::vector<Edge>& edges) {
  bool changed = false;
  for (const auto& [u, v, w] : edges) {
    if (dist[u] == LLONG_MAX) continue;
    auto d = dist[u] + w;
    if (d < dist[v]) {
      dist[v] = d;
      changed = true;
    }
  }

  return changed; 
}

bool checkNegCycle(std::vector<long long>& dist, const std::vector<Edge>& edges) {
  for (const auto& [u, v, w] : edges) {
    if (dist[u] == LLONG_MAX) continue;
    auto d = dist[u] + w;
    if (d < dist[v]) {
      return true;
    }
  }

  return false;
}

BFResult bellmanFord(int n, const std::vector<Edge>& edges, int src) {

  std::vector<long long> dist(n, LLONG_MAX);
  dist[src] = 0;
  for (int i{}; i <= n - 1; ++i)
    relaxAll(dist, edges);
  bool hasNegCycle = checkNegCycle(dist, edges);
  
  return {dist, hasNegCycle};
}
