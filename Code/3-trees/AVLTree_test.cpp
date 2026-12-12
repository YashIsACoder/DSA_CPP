#include "academy_test.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <new>
#include <random>
#include <set>
#include <vector>

static long g_blocks = 0;
void* operator new(std::size_t n) { ++g_blocks; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { if (p) { --g_blocks; std::free(p); } }
void operator delete(void* p, std::size_t) noexcept { if (p) { --g_blocks; std::free(p); } }
void* operator new[](std::size_t n) { ++g_blocks; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete[](void* p) noexcept { if (p) { --g_blocks; std::free(p); } }
void operator delete[](void* p, std::size_t) noexcept { if (p) { --g_blocks; std::free(p); } }

#include "AVLTree.hpp"

using VI = std::vector<int>;
using Node = AVLTree::Node;

// Returns the true height, or -1 with a reason in 'why' when any invariant is broken.
static int check(const Node* n, long lo, long hi, size_t& count, std::string& why) {
  if (!n) return 0;
  if (n->key <= lo || n->key >= hi) { why = "BST order broken at key " + std::to_string(n->key); return -1; }
  ++count;
  int l = check(n->left, lo, n->key, count, why);
  if (l < 0) return -1;
  int r = check(n->right, n->key, hi, count, why);
  if (r < 0) return -1;
  int h = 1 + std::max(l, r);
  if (n->height != h) { why = "stored height " + std::to_string(n->height) + " but real height " + std::to_string(h) + " at key " + std::to_string(n->key); return -1; }
  if (std::abs(l - r) > 1) { why = "unbalanced at key " + std::to_string(n->key) + " (" + std::to_string(l) + " vs " + std::to_string(r) + ")"; return -1; }
  return h;
}
static void validate(const AVLTree& t) {
  size_t count = 0;
  std::string why;
  int h = check(t.root(), -2000000000L, 2000000000L, count, why);
  if (h < 0) throw academy::Failure{why};
  CHECK_EQ(count, t.size());
}

TEST(rotation_cases_on_three_nodes) {
  { AVLTree t; for (int k : {3, 2, 1}) t.insert(k); validate(t); CHECK_EQ(t.root()->key, 2); }   // left-left
  { AVLTree t; for (int k : {1, 2, 3}) t.insert(k); validate(t); CHECK_EQ(t.root()->key, 2); }   // right-right
  { AVLTree t; for (int k : {3, 1, 2}) t.insert(k); validate(t); CHECK_EQ(t.root()->key, 2); }   // left-right
  { AVLTree t; for (int k : {1, 3, 2}) t.insert(k); validate(t); CHECK_EQ(t.root()->key, 2); }   // right-left
  AVLTree t;
  for (int k : {10, 20, 30, 40, 50, 25}) t.insert(k);
  validate(t);
  CHECK_EQ(t.root()->key, 30);
  CHECK_EQ(t.inorder(), (VI{10, 20, 25, 30, 40, 50}));
}

TEST(insert_ascending_stays_balanced) {
  AVLTree t;
  for (int i = 1; i <= 1000; ++i) { CHECK(t.insert(i)); }
  validate(t);
  CHECK_EQ(t.size(), (size_t)1000);
  CHECK(t.root()->height <= 11);
  for (int i = 1; i <= 1000; ++i) CHECK(t.contains(i));
  CHECK(!t.contains(0));
  CHECK(!t.contains(1001));
}

TEST(duplicates_are_ignored) {
  AVLTree t;
  CHECK(t.insert(5));
  CHECK(!t.insert(5));
  CHECK_EQ(t.size(), (size_t)1);
  validate(t);
}

TEST(erase_triggers_rotations) {
  AVLTree t;
  for (int k : {20, 10, 30, 5, 15, 25, 40, 3}) t.insert(k);
  validate(t);
  CHECK(t.erase(40));    // right side shrinks: forces a rotation at 30 or 20
  validate(t);
  CHECK(t.erase(25));
  validate(t);
  CHECK(t.erase(30));
  validate(t);
  CHECK_EQ(t.inorder(), (VI{3, 5, 10, 15, 20}));
  CHECK(!t.erase(99));
}

TEST(erase_two_children) {
  AVLTree t;
  for (int k = 1; k <= 31; ++k) t.insert(k);   // a perfect tree of height 5
  validate(t);
  CHECK(t.erase(16));    // the root
  validate(t);
  CHECK(t.erase(8));
  validate(t);
  CHECK(!t.contains(16));
  CHECK(!t.contains(8));
  CHECK_EQ(t.size(), (size_t)29);
}

TEST(invariants_after_random_operations) {
  std::mt19937 rng(2024);
  AVLTree t;
  std::set<int> oracle;
  for (int step = 0; step < 20000; ++step) {
    int key = (int)(rng() % 500);
    if (rng() % 5 < 3) CHECK_EQ(t.insert(key), oracle.insert(key).second);
    else CHECK_EQ(t.erase(key), oracle.erase(key) == 1);
    if (step % 97 == 0) validate(t);
  }
  validate(t);
  CHECK_EQ(t.inorder(), VI(oracle.begin(), oracle.end()));
  CHECK_EQ(t.size(), oracle.size());
}

TEST(height_respects_avl_bound) {
  std::mt19937 rng(99);
  AVLTree t;
  std::set<int> keys;
  while (keys.size() < 5000) { int k = (int)(rng() % 1000000); if (keys.insert(k).second) t.insert(k); }
  double bound = 1.45 * std::log2((double)t.size() + 2);
  CHECK(t.root()->height <= bound);
  for (int i = 0; i < 2000; ++i) t.erase(*keys.begin()), keys.erase(keys.begin());
  bound = 1.45 * std::log2((double)t.size() + 2);
  CHECK(t.root()->height <= bound);
  validate(t);
}

TEST(large_sorted_insert_is_fast) {
  AVLTree t;
  const int n = 200000;
  for (int i = 0; i < n; ++i) t.insert(i);
  CHECK_EQ(t.size(), (size_t)n);
  CHECK(t.root()->height <= 27);
  CHECK(t.contains(n - 1));
}

TEST(erase_everything) {
  AVLTree t;
  for (int i = 0; i < 500; ++i) t.insert((i * 211) % 500);
  for (int i = 0; i < 500; ++i) {
    CHECK(t.erase((i * 37) % 500));
    if (i % 25 == 0) validate(t);
  }
  CHECK_EQ(t.size(), (size_t)0);
  CHECK(t.root() == nullptr);
  CHECK(t.insert(1));
  validate(t);
}

TEST(frees_every_node) {
  long before = g_blocks;
  {
    AVLTree t;
    for (int i = 0; i < 300; ++i) t.insert((i * 53) % 301);
    for (int i = 0; i < 120; ++i) t.erase((i * 29) % 301);
  }
  CHECK_EQ(g_blocks, before);
}

ACADEMY_MAIN()
