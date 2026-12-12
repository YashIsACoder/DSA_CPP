#include "academy_test.hpp"
#include <cstddef>
#include <cstdlib>
#include <new>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

// Counts live heap blocks so a leaked node shows up.
static long g_blocks = 0;
void* operator new(std::size_t n) { ++g_blocks; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { if (p) { --g_blocks; std::free(p); } }
void operator delete(void* p, std::size_t) noexcept { if (p) { --g_blocks; std::free(p); } }
void* operator new[](std::size_t n) { ++g_blocks; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete[](void* p) noexcept { if (p) { --g_blocks; std::free(p); } }
void operator delete[](void* p, std::size_t) noexcept { if (p) { --g_blocks; std::free(p); } }

#include "BinaryTree.hpp"

using VI = std::vector<int>;
using VVI = std::vector<std::vector<int>>;

static void fill(BST& t) {  // the tree from the story
  for (int k : {8, 3, 10, 1, 6, 14, 4, 7, 13}) t.insert(k);
}

static bool ordered(const TreeNode* n, long lo, long hi, size_t& count) {
  if (!n) return true;
  if (n->val <= lo || n->val >= hi) return false;
  ++count;
  return ordered(n->left, lo, n->val, count) && ordered(n->right, n->val, hi, count);
}

TEST(insert_contains_size) {
  BST t;
  CHECK_EQ(t.size(), (size_t)0);
  CHECK(!t.contains(5));
  CHECK(t.insert(5));
  CHECK(t.insert(2));
  CHECK(t.insert(9));
  CHECK_EQ(t.size(), (size_t)3);
  CHECK(t.contains(2));
  CHECK(t.contains(9));
  CHECK(!t.contains(7));
  CHECK(t.root() != nullptr);
  CHECK_EQ(t.root()->val, 5);
}

TEST(duplicates_are_ignored) {
  BST t;
  CHECK(t.insert(4));
  CHECK(!t.insert(4));
  CHECK_EQ(t.size(), (size_t)1);
  CHECK_EQ(t.inorder(), (VI{4}));
}

TEST(depth_first_traversals) {
  BST t; fill(t);
  CHECK_EQ(t.preorder(), (VI{8, 3, 1, 6, 4, 7, 10, 14, 13}));
  CHECK_EQ(t.inorder(), (VI{1, 3, 4, 6, 7, 8, 10, 13, 14}));
  CHECK_EQ(t.postorder(), (VI{1, 4, 7, 6, 3, 13, 14, 10, 8}));
  BST e;
  CHECK(e.preorder().empty());
  CHECK(e.inorder().empty());
  CHECK(e.postorder().empty());
}

TEST(level_order_groups_levels) {
  BST t; fill(t);
  CHECK_EQ(t.levelOrder(), (VVI{{8}, {3, 10}, {1, 6, 14}, {4, 7, 13}}));
  BST e;
  CHECK(e.levelOrder().empty());
}

TEST(min_max_height) {
  BST t;
  CHECK_THROWS(t.min(), std::out_of_range);
  CHECK_THROWS(t.max(), std::out_of_range);
  CHECK_EQ(t.height(), 0);
  t.insert(5);
  CHECK_EQ(t.height(), 1);
  BST s; fill(s);
  CHECK_EQ(s.min(), 1);
  CHECK_EQ(s.max(), 14);
  CHECK_EQ(s.height(), 4);
}

TEST(erase_leaf_and_one_child) {
  BST t; fill(t);
  CHECK(t.erase(4));    // leaf
  CHECK(t.erase(14));   // one child (13)
  CHECK_EQ(t.inorder(), (VI{1, 3, 6, 7, 8, 10, 13}));
  CHECK_EQ(t.size(), (size_t)7);
  CHECK(!t.contains(14));
  CHECK(t.contains(13));
  size_t count = 0;
  CHECK(ordered(t.root(), -1000000, 1000000, count));
  CHECK_EQ(count, (size_t)7);
}

TEST(erase_two_children_and_root) {
  BST t; fill(t);
  CHECK(t.erase(3));    // two children, successor 4 is deeper
  CHECK_EQ(t.inorder(), (VI{1, 4, 6, 7, 8, 10, 13, 14}));
  CHECK(t.erase(8));    // the root, two children
  CHECK_EQ(t.inorder(), (VI{1, 4, 6, 7, 10, 13, 14}));
  CHECK(t.root() != nullptr);
  CHECK(t.root()->val != 8);
  size_t count = 0;
  CHECK(ordered(t.root(), -1000000, 1000000, count));
  BST one;
  one.insert(1);
  CHECK(one.erase(1));
  CHECK(one.root() == nullptr);
  CHECK_EQ(one.size(), (size_t)0);
  BST direct;  // successor is the direct right child
  for (int k : {5, 2, 8, 9}) direct.insert(k);
  CHECK(direct.erase(5));
  CHECK_EQ(direct.inorder(), (VI{2, 8, 9}));
}

TEST(erase_missing_returns_false) {
  BST t; fill(t);
  CHECK(!t.erase(100));
  BST e;
  CHECK(!e.erase(1));
  CHECK_EQ(t.size(), (size_t)9);
}

TEST(random_against_std_set) {
  std::mt19937 rng(12345);
  BST t;
  std::set<int> oracle;
  for (int step = 0; step < 6000; ++step) {
    int key = (int)(rng() % 300);
    if (rng() % 3 != 0) CHECK_EQ(t.insert(key), oracle.insert(key).second);
    else CHECK_EQ(t.erase(key), oracle.erase(key) == 1);
    CHECK_EQ(t.size(), oracle.size());
  }
  CHECK_EQ(t.inorder(), VI(oracle.begin(), oracle.end()));
  size_t count = 0;
  CHECK(ordered(t.root(), -1, 1000000, count));
  CHECK_EQ(count, oracle.size());
  for (int k = 0; k < 300; ++k) CHECK_EQ(t.contains(k), oracle.count(k) == 1);
}

TEST(frees_every_node) {
  long before = g_blocks;
  {
    BST t;
    for (int i = 0; i < 200; ++i) t.insert((i * 37) % 211);
    for (int i = 0; i < 80; ++i) t.erase((i * 53) % 211);
  }
  CHECK_EQ(g_blocks, before);
}

TEST(degenerate_chain_still_works) {
  BST t;
  const int n = 20000;
  for (int i = 0; i < n; ++i) t.insert(i);
  CHECK_EQ(t.height(), n);
  CHECK_EQ(t.inorder().size(), (size_t)n);
  CHECK_EQ(t.levelOrder().size(), (size_t)n);
  CHECK(t.erase(0));
  CHECK_EQ(t.min(), 1);
}

ACADEMY_MAIN()
