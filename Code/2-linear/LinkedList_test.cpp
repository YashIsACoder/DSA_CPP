#include "academy_test.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>
#include "LinkedList.hpp"

using VI = std::vector<int>;

struct Tracked {
  static int live;
  int v;
  Tracked(int x = 0) : v(x) { ++live; }
  Tracked(const Tracked& o) : v(o.v) { ++live; }
  Tracked& operator=(const Tracked&) = default;
  ~Tracked() { --live; }
  bool operator==(const Tracked& o) const { return v == o.v; }
};
int Tracked::live = 0;

static LinkedList<int> make(std::initializer_list<int> xs) {
  LinkedList<int> l;
  for (int x : xs) l.push_back(x);
  return l;
}

TEST(push_back_keeps_order) {
  LinkedList<int> l;
  CHECK(l.empty());
  for (int i = 1; i <= 5; ++i) l.push_back(i);
  CHECK_EQ(l.size(), (size_t)5);
  CHECK_EQ(l.toVector(), (VI{1, 2, 3, 4, 5}));
}

TEST(push_front_keeps_order) {
  LinkedList<int> l;
  for (int i = 1; i <= 4; ++i) l.push_front(i);
  CHECK_EQ(l.toVector(), (VI{4, 3, 2, 1}));
  l.push_back(0);
  CHECK_EQ(l.toVector(), (VI{4, 3, 2, 1, 0}));
}

TEST(pop_both_ends) {
  LinkedList<int> l = make({1, 2, 3, 4});
  CHECK_EQ(l.pop_front(), 1);
  CHECK_EQ(l.pop_back(), 4);
  CHECK_EQ(l.toVector(), (VI{2, 3}));
  CHECK_EQ(l.pop_back(), 3);
  CHECK_EQ(l.pop_back(), 2);
  CHECK(l.empty());
  l.push_back(9);  // tail must have been reset when the list emptied
  l.push_front(8);
  CHECK_EQ(l.toVector(), (VI{8, 9}));
}

TEST(pop_on_empty_throws) {
  LinkedList<int> l;
  CHECK_THROWS(l.pop_front(), std::out_of_range);
  CHECK_THROWS(l.pop_back(), std::out_of_range);
  l.push_back(1);
  l.pop_front();
  CHECK_THROWS(l.pop_front(), std::out_of_range);
}

TEST(insert_positions) {
  LinkedList<int> l = make({2, 4});
  l.insert(0, 1);
  l.insert(2, 3);
  l.insert(4, 5);  // i == size() is an append
  CHECK_EQ(l.toVector(), (VI{1, 2, 3, 4, 5}));
  l.push_back(6);  // tail updated by the append-insert
  CHECK_EQ(l.toVector(), (VI{1, 2, 3, 4, 5, 6}));
  CHECK_THROWS(l.insert(7, 0), std::out_of_range);
  LinkedList<int> e;
  e.insert(0, 42);
  CHECK_EQ(e.toVector(), (VI{42}));
}

TEST(erase_positions_and_tail) {
  LinkedList<int> l = make({1, 2, 3, 4, 5});
  l.erase(0);
  l.erase(3);  // the tail
  l.erase(1);
  CHECK_EQ(l.toVector(), (VI{2, 4}));
  l.push_back(7);  // tail must point at 4
  CHECK_EQ(l.toVector(), (VI{2, 4, 7}));
  CHECK_THROWS(l.erase(3), std::out_of_range);
  l.erase(0); l.erase(0); l.erase(0);
  CHECK(l.empty());
  CHECK_THROWS(l.erase(0), std::out_of_range);
  l.push_back(1);
  CHECK_EQ(l.toVector(), (VI{1}));
}

TEST(find_and_at) {
  LinkedList<int> l = make({5, 6, 7, 6});
  CHECK_EQ(l.find(6), 1);
  CHECK_EQ(l.find(5), 0);
  CHECK_EQ(l.find(99), -1);
  CHECK_EQ(l.at(2), 7);
  l.at(2) = 70;
  CHECK_EQ(l.toVector(), (VI{5, 6, 70, 6}));
  CHECK_THROWS(l.at(4), std::out_of_range);
  const LinkedList<int> c = make({1, 2});
  CHECK_EQ(c.find(2), 1);
}

TEST(reverse_in_place) {
  LinkedList<int> e;
  e.reverse();
  CHECK(e.empty());
  LinkedList<int> one = make({1});
  one.reverse();
  CHECK_EQ(one.toVector(), (VI{1}));
  LinkedList<int> l = make({1, 2, 3, 4, 5});
  l.reverse();
  CHECK_EQ(l.toVector(), (VI{5, 4, 3, 2, 1}));
  l.push_back(0);  // the old head is the new tail
  CHECK_EQ(l.toVector(), (VI{5, 4, 3, 2, 1, 0}));
  CHECK_EQ(l.pop_front(), 5);
  CHECK_EQ(l.pop_back(), 0);
  l.reverse();
  CHECK_EQ(l.toVector(), (VI{1, 2, 3, 4}));
}

TEST(deep_copy_is_independent) {
  LinkedList<int> a = make({1, 2, 3});
  LinkedList<int> b(a);
  b.push_back(4);
  b.at(0) = 100;
  CHECK_EQ(a.toVector(), (VI{1, 2, 3}));
  CHECK_EQ(b.toVector(), (VI{100, 2, 3, 4}));
  LinkedList<int> c = make({9, 9, 9, 9, 9});
  c = a;
  a.pop_front();
  CHECK_EQ(c.toVector(), (VI{1, 2, 3}));
  c = c;  // self-assignment
  CHECK_EQ(c.toVector(), (VI{1, 2, 3}));
  c.push_back(4);
  CHECK_EQ(c.size(), (size_t)4);
  LinkedList<int> empty;
  c = empty;
  CHECK(c.empty());
}

TEST(destroys_every_element) {
  CHECK_EQ(Tracked::live, 0);
  {
    LinkedList<Tracked> l;
    for (int i = 0; i < 10; ++i) l.push_back(Tracked(i));
    for (int i = 0; i < 5; ++i) l.push_front(Tracked(i));
    l.erase(3);
    l.insert(2, Tracked(77));
    l.pop_back();
    l.pop_front();
    LinkedList<Tracked> copy(l);
    l.reverse();
    CHECK_EQ(l.size(), copy.size());
  }
  CHECK_EQ(Tracked::live, 0);
}

TEST(large_list_is_fast_and_iterative) {
  {
    LinkedList<int> l;
    const int n = 300000;
    for (int i = 0; i < n; ++i) l.push_back(i);
    CHECK_EQ(l.size(), (size_t)n);
    l.reverse();
    CHECK_EQ(l.at(0), n - 1);
    LinkedList<int> copy(l);  // an iterative copy too
    CHECK_EQ(copy.size(), (size_t)n);
    for (int i = 0; i < 2000; ++i) l.pop_back();
    CHECK_EQ(l.size(), (size_t)(n - 2000));
  }  // destroying 300k nodes must not recurse
}

ACADEMY_MAIN()
