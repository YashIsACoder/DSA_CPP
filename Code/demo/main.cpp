#include <iostream>
#include <string>
#include <vector>

#include "../4-graphs/BFS.hpp"
#include "../3-trees/BinaryTree.hpp"
#include "../4-graphs/DFS.hpp"
#include "../4-graphs/Graph.hpp"
#include "../2-linear/LinkedList.hpp"

void print(const std::string& label, const std::vector<int>& v) {
  std::cout << label << ": ";
  for (int x : v) std::cout << x << ' ';
  std::cout << '\n';
}

int main() {
  LinkedList<int> list;
  for (int x : {1, 2, 3}) list.push_back(x);
  print("linked list", list.toVector());
  list.reverse();
  print("reversed", list.toVector());

  BST tree;
  for (int x : {5, 3, 8, 1, 4, 7, 9}) tree.insert(x);
  print("bst inorder", tree.inorder());
  print("bst preorder", tree.preorder());

  Graph g(5, false);
  g.addEdge(0, 1);
  g.addEdge(0, 2);
  g.addEdge(1, 3);
  g.addEdge(2, 3);
  g.addEdge(3, 4);
  std::cout << "graph has edge 1-3: " << (g.hasEdge(1, 3) ? "yes" : "no") << '\n';

  Adj adj = {{1, 2}, {0, 3}, {0, 3}, {1, 2, 4}, {3}};
  print("dfs from 0", dfsOrderRecursive(adj, 0));
  print("bfs from 0", bfsOrder(adj, 0));
  print("shortest path 0 to 4", shortestPath(adj, 0, 4));
}
