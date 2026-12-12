#pragma once

#include <stdexcept>
#include <utility>
#include <algorithm>
#include <vector>

class Graph {
  int n_;
  bool directed_;
  int edges_ = 0;
  std::vector<std::vector<std::pair<int, int>>> adj_;  // (neighbour, weight)

 public:
  Graph(int n, bool directed) : n_(n), directed_(directed), adj_(n) {}

  bool addEdge(int u, int v, int w = 1) {
    if (u == v) return false;
    if (u < 0 || u >= n_ || v < 0 || v >= n_) throw std::out_of_range("out of bounds");
    for (const auto& [neighbour, weight] : adj_[u]) {
      if (neighbour == v) return false;
    }
    adj_[u].push_back({v, w});
    if (!directed_) adj_[v].push_back({u, w});
    ++edges_;
    return true;
  }
  
  bool removeEdge(int u, int v) { 
    if (u < 0 || u >= n_ || v < 0 || v >= n_) throw std::out_of_range("out of bounds");
    auto initial_size = adj_[u].size();

    adj_[u].erase(
      std::remove_if(adj_[u].begin(), adj_[u].end(), [v](const auto& edge) {return edge.first == v;}),
      adj_[u].end()
    );
    
    if (adj_[u].size() == initial_size) return false;
    --edges_;
    
    if (!directed_) {
      adj_[v].erase(
        std::remove_if(adj_[v].begin(), adj_[v].end(), [u](const auto& edge) {return edge.first == u; }), 
        adj_[v].end()
      );
    }
    return true;
  }
  
  bool hasEdge(int u, int v) const { 
    if (u < 0 || u >= n_ || v < 0 || v >= n_) throw std::out_of_range("out of bounds");
    for (const auto& [n, weight] : adj_[u]) if (n == v) return true;
    return false;
  }
  
  const std::vector<std::pair<int, int>>& neighbors(int u) const { 
    return adj_.at(u); 
  }
  
  int degree(int u) const {
    int inDegree{}; int outDegree = static_cast<int>(adj_[u].size());

    
    return outDegree + inDegree;
  }
  
  int vertexCount() const { return n_; }
  
  int edgeCount() const { return edges_; }
};
