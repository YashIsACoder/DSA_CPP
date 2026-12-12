#include "academy_test.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <new>
#include <random>
#include <set>
#include <string>
#include <vector>

static long g_blocks = 0;
void* operator new(std::size_t n) { ++g_blocks; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { if (p) { --g_blocks; std::free(p); } }
void operator delete(void* p, std::size_t) noexcept { if (p) { --g_blocks; std::free(p); } }
void* operator new[](std::size_t n) { ++g_blocks; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete[](void* p) noexcept { if (p) { --g_blocks; std::free(p); } }
void operator delete[](void* p, std::size_t) noexcept { if (p) { --g_blocks; std::free(p); } }

#include "RedBlackTree.hpp"

using VI = std::vector<int>;

// Returns the black height, or -1 with a reason when a rule is broken.
static int check(const RBNode* n, long lo, long hi, size_t& count, int& height, int depth, std::string& why) {
  if (!n) { height = std::max(height, depth); return 1; }
  if (n->key <= lo || n->key >= hi) { why = "BST order broken at key " + std::to_string(n->key); return -1; }
  if (n->left && n->left->parent != n) { why = "parent pointer wrong below key " + std::to_string(n->key); return -1; }
  if (n->right && n->right->parent != n) { why = "parent pointer wrong below key " + std::to_string(n->key); return -1; }
  if (n->red && ((n->left && n->left->red) || (n->right && n->right->red))) { why = "red node " + std::to_string(n->key) + " has a red child"; return -1; }
  ++count;
  int l = check(n->left, lo, n->key, count, height, depth + 1, why);
  if (l < 0) return -1;
  int r = check(n->right, n->key, hi, count, height, depth + 1, why);
  if (r < 0) return -1;
  if (l != r) { why = "black heights differ below key " + std::to_string(n->key) + " (" + std::to_string(l) + " vs " + std::to_string(r) + ")"; return -1; }
  return l + (n->red ? 0 : 1);
}
static int validate(const RBTree& t) {
  const RBNode* root = t.root();
  if (!root) { CHECK_EQ(t.size(), (size_t)0); return 0; }
  if (root->red) throw academy::Failure{"the root must be black"};
  if (root->parent != nullptr) throw academy::Failure{"the root's parent must be nullptr"};
  size_t count = 0;
  int height = 0;
  std::string why;
  int bh = check(root, -2000000000L, 2000000000L, count, height, 0, why);
  if (bh < 0) throw academy::Failure{why};
  CHECK_EQ(count, t.size());
  return height;
}

TEST(first_insert_is_a_black_root) {
  RBTree t;
  CHECK(t.insert(10));
  CHECK(t.root() != nullptr);
  CHECK(!t.root()->red);
  CHECK_EQ(t.root()->key, 10);
  CHECK_EQ(t.size(), (size_t)1);
  validate(t);
}

TEST(three_ascending_rotates) {
  RBTree t;
  for (int k : {1, 2, 3}) t.insert(k);
  validate(t);
  CHECK_EQ(t.root()->key, 2);
  CHECK(!t.root()->red);
  CHECK(t.root()->left && t.root()->left->red);
  CHECK(t.root()->right && t.root()->right->red);
  RBTree d;
  for (int k : {3, 2, 1}) d.insert(k);
  validate(d);
  CHECK_EQ(d.root()->key, 2);
}

TEST(uncle_red_recolours) {
  RBTree t;
  for (int k : {10, 5, 15}) t.insert(k);   // 10 black, 5 and 15 red
  t.insert(1);                             // uncle (15) red: recolour, root stays 10
  validate(t);
  CHECK_EQ(t.root()->key, 10);
  CHECK(!t.root()->left->red);
  CHECK(!t.root()->right->red);
  CHECK(t.root()->left->left && t.root()->left->left->red);
}

TEST(inner_child_double_rotation) {
  RBTree t;
  for (int k : {10, 5, 15, 1}) t.insert(k);
  t.insert(3);   // the inner child of 1 under 5; whichever case applies, every rule must hold
  validate(t);
  RBTree u;
  for (int k : {20, 10, 30, 5}) u.insert(k);
  u.insert(7);
  validate(u);
  RBTree w;
  for (int k : {1, 3, 2}) w.insert(k);     // right-left shape
  validate(w);
  CHECK_EQ(w.root()->key, 2);
  CHECK_EQ(w.inorder(), (VI{1, 2, 3}));
}

TEST(duplicates_are_ignored) {
  RBTree t;
  CHECK(t.insert(4));
  CHECK(!t.insert(4));
  CHECK(t.insert(2));
  CHECK(!t.insert(2));
  CHECK_EQ(t.size(), (size_t)2);
  validate(t);
}

TEST(invariants_after_every_insert) {
  std::mt19937 rng(31337);
  RBTree t;
  std::set<int> oracle;
  for (int i = 0; i < 3000; ++i) {
    int key = (int)(rng() % 2000);
    CHECK_EQ(t.insert(key), oracle.insert(key).second);
    validate(t);
  }
  CHECK_EQ(t.inorder(), VI(oracle.begin(), oracle.end()));
  CHECK_EQ(t.size(), oracle.size());
  for (int k = 0; k < 2000; ++k) CHECK_EQ(t.contains(k), oracle.count(k) == 1);
}

TEST(height_respects_bound) {
  RBTree t;
  for (int i = 1; i <= 4095; ++i) t.insert(i);
  int h = validate(t);
  CHECK(h <= 2.0 * std::log2(4096.0));
  RBTree r;
  std::mt19937 rng(5);
  size_t n = 0;
  std::set<int> seen;
  while (n < 3000) { int k = (int)(rng() % 100000); if (seen.insert(k).second) { r.insert(k); ++n; } }
  CHECK(validate(r) <= 2.0 * std::log2((double)n + 1));
}

TEST(sorted_inserts_are_fast) {
  RBTree t;
  const int n = 200000;
  for (int i = 0; i < n; ++i) t.insert(i);
  CHECK_EQ(t.size(), (size_t)n);
  CHECK(t.contains(n / 2));
  CHECK(t.root()->parent == nullptr);
}

TEST(parent_pointers_are_consistent) {
  RBTree t;
  for (int i = 0; i < 200; ++i) t.insert((i * 73) % 211);
  validate(t);
  const RBNode* n = t.root();
  while (n->left) { CHECK(n->left->parent == n); n = n->left; }
}

TEST(frees_every_node) {
  long before = g_blocks;
  {
    RBTree t;
    for (int i = 0; i < 500; ++i) t.insert((i * 37) % 503);
  }
  CHECK_EQ(g_blocks, before);
}

ACADEMY_MAIN()
