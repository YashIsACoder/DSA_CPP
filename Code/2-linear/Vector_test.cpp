#include "academy_test.hpp"
#include <cstddef>
#include <stdexcept>
#include <utility>
#include "Vector.hpp"

// Counts every construction (including copies and moves) and every destruction.
struct Probe {
  static long live, copies, moves, made;
  int v;
  explicit Probe(int x = 0) : v(x) { ++live; ++made; }
  Probe(const Probe& o) : v(o.v) { ++live; ++copies; }
  Probe(Probe&& o) noexcept : v(o.v) { ++live; ++moves; }
  Probe& operator=(const Probe& o) { v = o.v; ++copies; return *this; }
  Probe& operator=(Probe&& o) noexcept { v = o.v; ++moves; return *this; }
  ~Probe() { --live; }
  static void reset() { copies = moves = made = 0; }
};
long Probe::live = 0, Probe::copies = 0, Probe::moves = 0, Probe::made = 0;

struct NoDefault {
  int v;
  explicit NoDefault(int x) : v(x) {}
};

TEST(push_back_and_index) {
  Vector<int> v;
  CHECK(v.empty());
  for (int i = 0; i < 100; ++i) v.push_back(i * 3);
  CHECK_EQ(v.size(), (size_t)100);
  for (int i = 0; i < 100; ++i) CHECK_EQ(v[i], i * 3);
  v[5] = -1;
  CHECK_EQ(v.at(5), -1);
}

TEST(capacity_doubles_from_one) {
  Vector<int> v;
  CHECK_EQ(v.capacity(), (size_t)0);
  size_t expected[] = {1, 2, 4, 4, 8, 8, 8, 8, 16};
  for (int i = 0; i < 9; ++i) {
    v.push_back(i);
    CHECK_EQ(v.capacity(), expected[i]);
  }
}

TEST(amortised_transfers_under_3n) {
  const int n = 100000;
  Probe::reset();
  {
    Vector<Probe> v;
    Probe p(7);
    for (int i = 0; i < n; ++i) v.push_back(p);
    long transfers = Probe::copies + Probe::moves;
    CHECK(transfers <= 3L * n);
    CHECK(transfers >= n);
    CHECK_EQ(v.size(), (size_t)n);
  }
}

TEST(reserve_semantics) {
  Probe::reset();
  {
    Vector<Probe> v;
    v.reserve(50);
    CHECK_EQ(v.capacity(), (size_t)50);
    CHECK_EQ(v.size(), (size_t)0);
    CHECK_EQ(Probe::live, 0);  // reserving must not construct elements
    v.reserve(10);             // never shrinks
    CHECK_EQ(v.capacity(), (size_t)50);
    Probe::reset();
    for (int i = 0; i < 50; ++i) v.push_back(Probe(i));
    CHECK_EQ(v.capacity(), (size_t)50);
    CHECK_EQ(Probe::copies + Probe::moves, 50L);  // one transfer per push, none from relocation
    v.push_back(Probe(50));
    CHECK_EQ(v.capacity(), (size_t)100);
    CHECK_EQ(v[49].v, 49);
  }
  CHECK_EQ(Probe::live, 0);
}

TEST(pop_back_destroys_immediately) {
  Vector<Probe> v;
  for (int i = 0; i < 5; ++i) v.push_back(Probe(i));
  CHECK_EQ(Probe::live, 5);
  v.pop_back();
  CHECK_EQ(Probe::live, 4);
  CHECK_EQ(v.size(), (size_t)4);
  CHECK_EQ(v.capacity(), (size_t)8);  // capacity is kept
  CHECK_EQ(v[3].v, 3);
}

TEST(at_and_pop_bounds) {
  Vector<int> v;
  CHECK_THROWS(v.at(0), std::out_of_range);
  CHECK_THROWS(v.pop_back(), std::out_of_range);
  v.push_back(1);
  CHECK_EQ(v.at(0), 1);
  CHECK_THROWS(v.at(1), std::out_of_range);
  v.pop_back();
  CHECK_THROWS(v.pop_back(), std::out_of_range);
}

TEST(push_back_of_own_element) {
  Vector<std::string> v;
  v.push_back(std::string(40, 'x'));
  for (int i = 0; i < 20; ++i) v.push_back(v[0]);  // each growth point reads from the block being replaced
  CHECK_EQ(v.size(), (size_t)21);
  for (size_t i = 0; i < v.size(); ++i) CHECK_EQ(v[i], std::string(40, 'x'));
  Vector<int> w;
  w.push_back(9);
  w.push_back(w[0]);
  w.push_back(w[1]);
  CHECK_EQ(w[2], 9);
}

TEST(deep_copy_is_independent) {
  Vector<int> a;
  for (int i = 0; i < 10; ++i) a.push_back(i);
  Vector<int> b(a);
  b[0] = 100;
  b.push_back(11);
  CHECK_EQ(a[0], 0);
  CHECK_EQ(a.size(), (size_t)10);
  CHECK_EQ(b.size(), (size_t)11);
  Vector<int> c;
  c.push_back(5);
  c = a;
  a[1] = -7;
  CHECK_EQ(c[1], 1);
  CHECK_EQ(c.size(), (size_t)10);
  c = c;
  CHECK_EQ(c.size(), (size_t)10);
  CHECK_EQ(c[9], 9);
}

TEST(no_default_constructor_needed) {
  Vector<NoDefault> v;
  for (int i = 0; i < 10; ++i) v.push_back(NoDefault(i));
  v.reserve(64);
  CHECK_EQ(v[9].v, 9);
  CHECK_EQ(v.size(), (size_t)10);
}

TEST(destroys_every_element) {
  CHECK_EQ(Probe::live, 0);
  {
    Vector<Probe> v;
    for (int i = 0; i < 37; ++i) v.push_back(Probe(i));
    v.pop_back();
    Vector<Probe> w(v);
    CHECK_EQ(Probe::live, 72);
    v = w;
    CHECK_EQ(Probe::live, 72);
  }
  CHECK_EQ(Probe::live, 0);
}

ACADEMY_MAIN()
