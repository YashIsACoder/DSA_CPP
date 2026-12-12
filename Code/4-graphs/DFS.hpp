#pragma once

#include <vector>
#include <stack>

using Adj = std::vector<std::vector<int>>;

std::vector<int> dfsOrder(const Adj& adj, int start) {
  std::stack<int> stk{};
  std::vector<int> res{};
  std::vector<bool> seen(adj.size(), false);

  stk.push(start);

  while (!stk.empty()) {
    int node = stk.top(); stk.pop();

    if (seen[node]) continue;
    
    seen[node] = true;
    res.push_back(node);

    for (auto it = adj[node].rbegin(); it != adj[node].rend(); ++it) {
      int v = *it;
      if (!seen[v]) {
        stk.push(v);
      }
    }
  }

  return res;
}

bool hasPath(const Adj& adj, int s, int t) {
  auto path = dfsOrder(adj, s);
  for (int v : path) {
    if (v == t) return true;
  }
  return false;
}

int countComponents(const Adj& adj) {
  int n = static_cast<int>(adj.size());
  std::vector<int> seen(n, 0);
  int components{};

  for (int i{}; i < n; ++i) {
    if (!seen[i]) {
      std::stack<int> stk{};
      stk.push(i);
      seen[i] = 1;
      components++;

      while (!stk.empty()) {
        int node = stk.top(); stk.pop();
        for (int v : adj[node]) {
          if (seen[v]) continue;
          seen[v] = 1;
          stk.push(v);
        }
      }
    }
  }

  return components;
}

bool hasCycleDirected(const Adj& adj) {
    int n = static_cast<int>(adj.size());
    std::vector<int> state(n, 0); // 0: unvisited, 1: visiting, 2: visited

    for (int i = 0; i < n; ++i) {
        if (state[i] != 0) continue;
      
        std::stack<std::pair<int, int>> stk;
        stk.push({i, 0});

        while (!stk.empty()) {
            auto [node, step] = stk.top();
            stk.pop();

            if (step == 0) {
                if (state[node] == 1) return true; // Found cycle
                if (state[node] == 2) continue;

                state[node] = 1; // Mark as visiting
                stk.push({node, 1}); // Re-push to clear its state later

                // Push neighbors
                for (int v : adj[node]) {
                    if (state[v] == 1) return true; // Direct back-edge check
                    if (state[v] == 0) stk.push({v, 0});
                }
            } else {
                state[node] = 2; // Leaving node, fully processed
            }
        }
    }
    return false;
}

// recursive version, same order as dfsOrder
void dfsVisit(const Adj& adj, int node, std::vector<bool>& seen, std::vector<int>& res) {
  seen[node] = true;
  res.push_back(node);
  for (int v : adj[node]) {
    if (!seen[v]) dfsVisit(adj, v, seen, res);
  }
}

std::vector<int> dfsOrderRecursive(const Adj& adj, int start) {
  std::vector<bool> seen(adj.size(), false);
  std::vector<int> res{};
  dfsVisit(adj, start, seen, res);
  return res;
}
