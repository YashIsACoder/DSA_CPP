# C++ Data Structures and Algorithms

C++17 implementations of core data structures and algorithms, each with tests.

## Layout

```
Code/
  1-fundamentals/   pointers, recursion, memory
  2-linear/         linked list, vector, hash table, stack and queue
  3-trees/          BST, trie, AVL tree, red-black tree, heap
  4-graphs/         graph, DFS, BFS, union-find, MST, Dijkstra, Bellman-Ford
  5-algorithms/     sorting, quickselect, bit manipulation, singleton, factory
  demo/             main.cpp, a short demo
ADM/                practice code from The Algorithm Design Manual
```

Each folder has one `.hpp` per topic with its `_test.cpp` next to it.

## Running

Needs a C++17 compiler (g++ or clang++).

```
cd Code
make test              # run all tests
make test NAME=Trie    # run one file's tests
make demo              # run the demo
```

## Contents

**1-fundamentals**

| File | Contents |
|---|---|
| `Pointers.hpp` | Pointer and linked-chain exercises |
| `Recursion.hpp` | Fast power, subsets, permutations, grid paths, Tower of Hanoi |
| `Memory.hpp` | Buffer with copy/move semantics |

**2-linear**

| File | Contents |
|---|---|
| `LinkedList.hpp` | Singly linked list: push/pop front and back, insert, erase, find, reverse |
| `Vector.hpp` | Dynamic array with amortised O(1) push |
| `HashTable.hpp` | Hash map with chaining and rehashing |
| `StackQueue.hpp` | Stack, ring-buffer queue, RPN evaluation |

**3-trees**

| File | Contents |
|---|---|
| `BinaryTree.hpp` | Binary search tree: insert, erase, contains, min/max, traversals, height |
| `Trie.hpp` | Prefix tree: insert, search, startsWith, countPrefix, erase |
| `AVLTree.hpp` | Self-balancing BST with rotations |
| `RedBlackTree.hpp` | Red-black tree insert with recolouring and rotations |
| `Heap.hpp` | Min-heap, heapsort, k smallest |

**4-graphs**

| File | Contents |
|---|---|
| `Graph.hpp` | Graph as an adjacency list: add/remove edge, degree |
| `DFS.hpp` | Depth first search, recursive and iterative, components, cycle check |
| `BFS.hpp` | Breadth first search, shortest distances and path |
| `UnionFind.hpp` | Union by size with path compression |
| `MST.hpp` | Kruskal and Prim |
| `Dijkstra.hpp` | Single-source shortest paths with a min-heap |
| `BellmanFord.hpp` | Shortest paths with negative edges, negative cycle check |

**5-algorithms**

| File | Contents |
|---|---|
| `Sorting.hpp` | Merge sort, quicksort, lower/upper bound |
| `QuickSelect.hpp` | k-th smallest with a random pivot and 3-way partition |
| `BitManipulation.hpp` | Bit tricks: counting bits, powers of two, masks |
| `Singleton.hpp` | Thread-safe singleton logger |
| `Factory.hpp` | Shape factory with a creator registry |
