#include "academy_test.hpp"
#include <cstddef>
#include <cstdlib>
#include <map>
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

#include "Trie.hpp"

TEST(insert_and_search) {
  Trie t;
  CHECK(!t.search("apple"));
  CHECK(t.insert("apple"));
  CHECK(t.search("apple"));
  CHECK(!t.search("app"));
  CHECK(!t.search("apples"));
  CHECK(t.insert("app"));
  CHECK(t.search("app"));
}

TEST(prefix_is_not_a_word) {
  Trie t;
  t.insert("car");
  t.insert("card");
  CHECK(!t.search("ca"));
  CHECK(t.startsWith("ca"));
  CHECK(t.startsWith("car"));
  CHECK(t.startsWith("card"));
  CHECK(!t.startsWith("cards"));
  CHECK(!t.startsWith("d"));
}

TEST(count_prefix) {
  Trie t;
  for (const char* w : {"car", "card", "care", "cat", "dog"}) t.insert(w);
  CHECK_EQ(t.countPrefix("ca"), 4);
  CHECK_EQ(t.countPrefix("car"), 3);
  CHECK_EQ(t.countPrefix("card"), 1);
  CHECK_EQ(t.countPrefix("d"), 1);
  CHECK_EQ(t.countPrefix("x"), 0);
  CHECK_EQ(t.countPrefix("cart"), 0);
  CHECK_EQ(t.countPrefix(""), 5);
}

TEST(duplicate_insert_counts_once) {
  Trie t;
  CHECK(t.insert("tree"));
  CHECK(!t.insert("tree"));
  CHECK(!t.insert("tree"));
  CHECK_EQ(t.countPrefix("tr"), 1);
  CHECK_EQ(t.countPrefix(""), 1);
  CHECK(t.erase("tree"));
  CHECK_EQ(t.countPrefix("tr"), 0);
}

TEST(erase_keeps_shared_prefix) {
  Trie t;
  t.insert("car");
  t.insert("card");
  t.insert("care");
  CHECK(t.erase("card"));
  CHECK(!t.search("card"));
  CHECK(t.search("car"));
  CHECK(t.search("care"));
  CHECK_EQ(t.countPrefix("car"), 2);
  CHECK(t.erase("car"));
  CHECK(!t.search("car"));
  CHECK(t.startsWith("car"));  // care still passes through
  CHECK(t.search("care"));
  CHECK_EQ(t.countPrefix("car"), 1);
}

TEST(erase_missing_returns_false) {
  Trie t;
  t.insert("car");
  CHECK(!t.erase("ca"));    // a prefix, not a word
  CHECK(!t.erase("cars"));
  CHECK(!t.erase("zzz"));
  CHECK(t.search("car"));
  CHECK_EQ(t.countPrefix("c"), 1);
}

TEST(erase_frees_unused_nodes) {
  Trie t;
  t.insert("base");
  long before = g_blocks;
  t.insert("basement");  // adds m-e-n-t
  CHECK(g_blocks > before);
  CHECK(t.erase("basement"));
  CHECK_EQ(g_blocks, before);
  t.insert("zebra");
  long withZebra = g_blocks;
  CHECK(t.erase("zebra"));
  CHECK(g_blocks < withZebra);
  CHECK(t.search("base"));
}

TEST(empty_string_is_a_word) {
  Trie t;
  CHECK(!t.search(""));
  CHECK(t.insert(""));
  CHECK(t.search(""));
  CHECK_EQ(t.countPrefix(""), 1);
  t.insert("a");
  CHECK_EQ(t.countPrefix(""), 2);
  CHECK(t.erase(""));
  CHECK(!t.search(""));
  CHECK(t.search("a"));
}

TEST(frees_everything) {
  long before = g_blocks;
  {
    Trie t;
    for (const char* w : {"alpha", "alphabet", "beta", "gamma", "gam", "delta"}) t.insert(w);
    t.erase("gam");
  }
  CHECK_EQ(g_blocks, before);
}

TEST(many_random_words) {
  std::mt19937 rng(7);
  Trie t;
  std::set<std::string> oracle;
  auto word = [&]() {
    std::string s;
    int len = 1 + (int)(rng() % 7);
    for (int i = 0; i < len; ++i) s += (char)('a' + rng() % 4);
    return s;
  };
  for (int step = 0; step < 20000; ++step) {
    std::string w = word();
    if (rng() % 3 != 0) CHECK_EQ(t.insert(w), oracle.insert(w).second);
    else CHECK_EQ(t.erase(w), oracle.erase(w) == 1);
  }
  for (int q = 0; q < 300; ++q) {
    std::string p = word();
    int expected = 0;
    for (const std::string& w : oracle) if (w.compare(0, p.size(), p) == 0) ++expected;
    CHECK_EQ(t.countPrefix(p), expected);
    CHECK_EQ(t.search(p), oracle.count(p) == 1);
    CHECK_EQ(t.startsWith(p), expected > 0);
  }
}

ACADEMY_MAIN()
