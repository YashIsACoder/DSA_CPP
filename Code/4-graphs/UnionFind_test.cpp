#include "academy_test.hpp"
#include <random>
#include <vector>
#include "UnionFind.hpp"

TEST(starts_as_singletons) {
  UnionFind uf(5);
  CHECK_EQ(uf.components(), 5);
  for (int i = 0; i < 5; ++i) { CHECK_EQ(uf.find(i), i); CHECK_EQ(uf.sizeOf(i), 1); }
  CHECK(!uf.connected(0, 1));
  CHECK(uf.connected(2, 2));
}

TEST(unite_merges_and_reports) {
  UnionFind uf(4);
  CHECK(uf.unite(0, 1));
  CHECK(!uf.unite(0, 1));
  CHECK(!uf.unite(1, 0));
  CHECK(uf.unite(2, 3));
  CHECK(uf.unite(1, 3));
  CHECK(!uf.unite(0, 2));
}

TEST(connected_is_transitive) {
  UnionFind uf(6);
  uf.unite(0, 1);
  uf.unite(1, 2);
  uf.unite(3, 4);
  CHECK(uf.connected(0, 2));
  CHECK(uf.connected(2, 0));
  CHECK(uf.connected(3, 4));
  CHECK(!uf.connected(2, 3));
  CHECK(!uf.connected(5, 0));
  CHECK_EQ(uf.find(0), uf.find(2));
}

TEST(components_counter) {
  UnionFind uf(6);
  CHECK_EQ(uf.components(), 6);
  uf.unite(0, 1);
  CHECK_EQ(uf.components(), 5);
  uf.unite(0, 1);
  CHECK_EQ(uf.components(), 5);
  uf.unite(2, 3); uf.unite(4, 5); uf.unite(1, 2); uf.unite(3, 4);
  CHECK_EQ(uf.components(), 1);
}

TEST(size_of_tracks_merges) {
  UnionFind uf(7);
  uf.unite(0, 1); uf.unite(1, 2);
  uf.unite(3, 4);
  CHECK_EQ(uf.sizeOf(0), 3);
  CHECK_EQ(uf.sizeOf(2), 3);
  CHECK_EQ(uf.sizeOf(4), 2);
  CHECK_EQ(uf.sizeOf(6), 1);
  uf.unite(2, 4);
  CHECK_EQ(uf.sizeOf(3), 5);
  CHECK_EQ(uf.sizeOf(0), 5);
}

TEST(deep_chain_does_not_overflow) {
  const int n = 100000;
  UnionFind uf(n);
  for (int i = 0; i + 1 < n; ++i) uf.unite(i, i + 1);
  CHECK(uf.connected(0, n - 1));
  CHECK_EQ(uf.components(), 1);
  CHECK_EQ(uf.sizeOf(12345), n);
}

TEST(chain_then_many_finds_is_fast) {
  const int n = 200000;
  UnionFind uf(n);
  for (int i = 0; i + 1 < n; ++i) uf.unite(i, i + 1);
  long long sum = 0;
  for (int rep = 0; rep < 20; ++rep)
    for (int i = 0; i < n; ++i) sum += (uf.find(i) == uf.find(0));
  CHECK_EQ(sum, 20LL * n);
}

TEST(random_against_naive_labels) {
  std::mt19937 rng(77);
  const int n = 300;
  UnionFind uf(n);
  std::vector<int> label(n);
  for (int i = 0; i < n; ++i) label[i] = i;
  int components = n;
  for (int step = 0; step < 3000; ++step) {
    int a = (int)(rng() % n), b = (int)(rng() % n);
    if (rng() % 2) {
      bool merged = label[a] != label[b];
      CHECK_EQ(uf.unite(a, b), merged);
      if (merged) {
        int from = label[b], to = label[a];
        for (int& l : label) if (l == from) l = to;
        --components;
      }
    } else {
      CHECK_EQ(uf.connected(a, b), label[a] == label[b]);
    }
  }
  CHECK_EQ(uf.components(), components);
  for (int i = 0; i < n; ++i) {
    int expected = 0;
    for (int j = 0; j < n; ++j) if (label[j] == label[i]) ++expected;
    CHECK_EQ(uf.sizeOf(i), expected);
  }
}

TEST(million_random_operations) {
  std::mt19937 rng(2025);
  const int n = 500000;
  UnionFind uf(n);
  long long hits = 0;
  for (int i = 0; i < 1000000; ++i) {
    int a = (int)(rng() % n), b = (int)(rng() % n);
    if (i % 2) uf.unite(a, b); else hits += uf.connected(a, b);
  }
  CHECK(uf.components() < n);
  CHECK(hits >= 0);
}

ACADEMY_MAIN()
