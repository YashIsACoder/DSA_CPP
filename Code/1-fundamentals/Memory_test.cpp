#include "academy_test.hpp"
#include <cstddef>
#include <cstdlib>
#include <new>
#include <stdexcept>
#include <utility>
#include <vector>

static long g_blocks = 0;
void* operator new(std::size_t n) { ++g_blocks; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { if (p) { --g_blocks; std::free(p); } }
void operator delete(void* p, std::size_t) noexcept { if (p) { --g_blocks; std::free(p); } }
void* operator new[](std::size_t n) { ++g_blocks; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete[](void* p) noexcept { if (p) { --g_blocks; std::free(p); } }
void operator delete[](void* p, std::size_t) noexcept { if (p) { --g_blocks; std::free(p); } }

// Stops the optimiser from removing an allocation it can prove nobody looks at, which would defeat the block count.
#define KEEP(x) asm volatile("" : : "g"(&(x)) : "memory")

#include "Memory.hpp"

// Leaves recently freed heap memory full of non-zero bytes, so an uninitialised block shows up as garbage.
static void dirtyTheHeap() {
  for (int round = 0; round < 3; ++round) {
    int* junk = new int[512];
    for (int i = 0; i < 512; ++i) junk[i] = 0x55555555;
    delete[] junk;
  }
}

TEST(construct_zeroed_and_size) {
  dirtyTheHeap();
  IntBuffer b(64);
  CHECK_EQ(b.size(), 64);
  for (int i = 0; i < 64; ++i) CHECK_EQ(b[i], 0);
  b[2] = 7;
  CHECK_EQ(b[2], 7);
  CHECK_EQ(b.at(2), 7);
  b.at(3) = 11;
  CHECK_EQ(b[3], 11);
  IntBuffer empty(0);
  CHECK_EQ(empty.size(), 0);
}

TEST(at_bounds_throw) {
  IntBuffer b(3);
  CHECK_THROWS(b.at(-1), std::out_of_range);
  CHECK_THROWS(b.at(3), std::out_of_range);
  CHECK_THROWS(b.at(100), std::out_of_range);
  CHECK_EQ(b.at(2), 0);
  const IntBuffer c(2);
  CHECK_THROWS(c.at(2), std::out_of_range);
  CHECK_THROWS(c.at(-5), std::out_of_range);
  CHECK_EQ(c.at(1), 0);
  IntBuffer z(0);
  CHECK_THROWS(z.at(0), std::out_of_range);
}

TEST(destructor_frees_memory) {
  long before = g_blocks;
  {
    IntBuffer b(100);
    KEEP(b);
    CHECK(g_blocks > before);
  }
  CHECK_EQ(g_blocks, before);
  {
    IntBuffer e(0);
  }
  CHECK_EQ(g_blocks, before);
}

TEST(copy_is_deep) {
  IntBuffer a(4);
  for (int i = 0; i < 4; ++i) a[i] = i + 1;
  IntBuffer b(a);
  CHECK_EQ(b.size(), 4);
  for (int i = 0; i < 4; ++i) CHECK_EQ(b[i], i + 1);
  b[0] = 99;
  CHECK_EQ(a[0], 1);
  a[1] = -5;
  CHECK_EQ(b[1], 2);
  long before = g_blocks;
  {
    IntBuffer c(a);
    KEEP(c);
    CHECK(g_blocks > before);
  }
  CHECK_EQ(g_blocks, before);
  { IntBuffer d(a); }
  CHECK_EQ(a[3], 4);
  IntBuffer e(0);
  IntBuffer f(e);
  CHECK_EQ(f.size(), 0);
}

TEST(copy_assignment_deep_and_self_safe) {
  IntBuffer a(3);
  a[0] = 1; a[1] = 2; a[2] = 3;
  IntBuffer b(5);
  KEEP(a); KEEP(b);
  long before = g_blocks;
  b = a;
  CHECK_EQ(b.size(), 3);
  for (int i = 0; i < 3; ++i) CHECK_EQ(b[i], i + 1);
  b[0] = 50;
  CHECK_EQ(a[0], 1);
  CHECK_EQ(g_blocks, before);
  IntBuffer& same = a;
  a = same;
  CHECK_EQ(a.size(), 3);
  CHECK_EQ(a[0], 1);
  CHECK_EQ(a[2], 3);
  IntBuffer small(1), other(1);
  small = other = a;
  CHECK_EQ(small.size(), 3);
  CHECK_EQ(other[1], 2);
  IntBuffer none(0);
  small = none;
  CHECK_EQ(small.size(), 0);
}

TEST(move_construct_steals) {
  IntBuffer a(4);
  a[3] = 8;
  KEEP(a);
  long before = g_blocks;
  IntBuffer b(std::move(a));
  KEEP(b);
  CHECK_EQ(g_blocks, before);
  CHECK_EQ(b.size(), 4);
  CHECK_EQ(b[3], 8);
  CHECK_EQ(a.size(), 0);
  a = IntBuffer(2);
  CHECK_EQ(a.size(), 2);
  CHECK_EQ(a[1], 0);
  auto make = [](int n) { IntBuffer t(n); t[0] = n; return t; };
  IntBuffer m = make(1000);
  CHECK_EQ(m.size(), 1000);
  CHECK_EQ(m[0], 1000);
}

TEST(move_assignment_frees_old) {
  IntBuffer a(3);
  a[1] = 5;
  IntBuffer b(10);
  KEEP(a); KEEP(b);
  long before = g_blocks;
  b = std::move(a);
  CHECK_EQ(g_blocks, before - 1);
  CHECK_EQ(b.size(), 3);
  CHECK_EQ(b[1], 5);
  CHECK_EQ(a.size(), 0);
}

TEST(resize_keeps_prefix_and_zero_fills) {
  dirtyTheHeap();
  IntBuffer b(3);
  b[0] = 1; b[1] = 2; b[2] = 3;
  b.resize(5);
  CHECK_EQ(b.size(), 5);
  CHECK_EQ(b[0], 1); CHECK_EQ(b[1], 2); CHECK_EQ(b[2], 3);
  CHECK_EQ(b[3], 0); CHECK_EQ(b[4], 0);
  b[4] = 9;
  b.resize(2);
  CHECK_EQ(b.size(), 2);
  CHECK_EQ(b[0], 1); CHECK_EQ(b[1], 2);
  b.resize(2);
  CHECK_EQ(b[1], 2);
  b.resize(0);
  CHECK_EQ(b.size(), 0);
  b.resize(4);
  for (int i = 0; i < 4; ++i) CHECK_EQ(b[i], 0);
  IntBuffer g(1);
  dirtyTheHeap();
  g.resize(200);
  for (int i = 1; i < 200; ++i) CHECK_EQ(g[i], 0);
  long before = g_blocks;
  {
    IntBuffer r(2);
    for (int k = 0; k < 50; ++k) r.resize((k * 3) % 17 + 1);
  }
  CHECK_EQ(g_blocks, before);
}

TEST(no_leaks_after_churn) {
  long before = g_blocks;
  {
    std::vector<IntBuffer> v;
    for (int i = 0; i < 200; ++i) {
      IntBuffer b(i % 7 + 1);
      b[0] = i;
      v.push_back(b);
      v.push_back(std::move(b));
    }
    CHECK_EQ(v.size(), (std::size_t)400);
    for (int i = 0; i < 200; ++i) {
      CHECK_EQ(v[2 * i][0], i);
      CHECK_EQ(v[2 * i + 1][0], i);
    }
    IntBuffer big(1000);
    big = v[3];
    big.resize(10);
    v[0] = std::move(big);
    std::vector<IntBuffer> w = v;
    CHECK_EQ(w.size(), v.size());
    v.clear();
    CHECK_EQ(w[2][0], 1);
  }
  CHECK_EQ(g_blocks, before);
}

ACADEMY_MAIN()
