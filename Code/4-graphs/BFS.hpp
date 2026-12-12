#pragma once

#include <algorithm>
#include <queue>
#include <vector>

using Adj = std::vector<std::vector<int>>;

std::vector<int> bfsOrder(const Adj& adj, int start) {
  int n = static_cast<int>(adj.size());

  std::vector<int> seen(n, 0);
  std::queue<int> q{};
  std::vector<int> order{};

  q.push(start);
  seen[start] = 1;

  while (!q.empty()) {
    auto node = q.front(); q.pop();
    order.push_back(node);

    for (int neighbour : adj[node]) {
      if (!seen[neighbour]) {
        q.push(neighbour);
        seen[neighbour] = 1;
      }
    }
  }

  return order;
}

std::vector<int> shortestDistances(const Adj& adj, int s) {
    int n = static_cast<int>(adj.size());
    std::vector<int> dist(n, -1);
    std::queue<int> q{};

    dist[s] = 0;
    q.push(s);

    while (!q.empty()) {
        auto node = q.front();
        q.pop();

        for (int neighbour : adj[node]) {
            if (dist[neighbour] == -1) {
                dist[neighbour] = dist[node] + 1;
                q.push(neighbour);
            }
        }
    }
    return dist;
}

std::vector<int> shortestPath(const Adj& adj, int s, int t) {
    if (s == t) return {s};
    int n = static_cast<int>(adj.size());
    std::vector<int> seen(n, 0);
    std::vector<int> parent(n, -1);
    std::queue<int> q{};

    seen[s] = 1;
    q.push(s);

    bool found = false;
    while (!q.empty()) {
        auto node = q.front();
        q.pop();

        if (node == t) {
            found = true;
            break;
        }

        for (int neighbour : adj[node]) {
            if (!seen[neighbour]) {
                seen[neighbour] = 1;
                parent[neighbour] = node;
                q.push(neighbour);
            }
        }
    }

    if (!found) return {};

    std::vector<int> path{};
    for (int v = t; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    std::reverse(path.begin(), path.end());
    return path;
}
