#include "academy_test.hpp"
#include <cmath>
#include <cstddef>
#include <string>
#include <vector>

#include "HashTable.hpp"

static std::size_t oracleHash(const std::string& s) {
  std::size_t h = 0;
  for (unsigned char c : s) h = h * 31 + c;
  return h;
}

TEST(poly_hash_values) {
  CHECK_EQ(polyHash(""), (std::size_t)0);
  CHECK_EQ(polyHash("a"), (std::size_t)97);
  CHECK_EQ(polyHash("ab"), (std::size_t)3105);
  CHECK_EQ(polyHash("abc"), (std::size_t)96354);
  CHECK_EQ(polyHash("ba"), (std::size_t)3135);
  CHECK_EQ(polyHash("Aa"), polyHash("BB"));
  CHECK_EQ(polyHash("Aa"), (std::size_t)2112);
  CHECK_EQ(polyHash("\xe9"), (std::size_t)233);
  std::string longer(100, 'z');
  CHECK_EQ(polyHash(longer), oracleHash(longer));
  for (int i = 0; i < 50; ++i) {
    std::string s = "word" + std::to_string(i * 7919) + "tail";
    CHECK_EQ(polyHash(s), oracleHash(s));
  }
}

TEST(put_get_overwrite) {
  HashMap m;
  int out = -1;
  CHECK_EQ(m.size(), 0);
  CHECK(!m.get("a", out));
  CHECK_EQ(out, -1);
  m.put("a", 1);
  CHECK(m.get("a", out));
  CHECK_EQ(out, 1);
  m.put("a", 2);
  CHECK(m.get("a", out));
  CHECK_EQ(out, 2);
  CHECK_EQ(m.size(), 1);
  m.put("b", 3);
  CHECK_EQ(m.size(), 2);
  out = 99;
  CHECK(!m.get("c", out));
  CHECK_EQ(out, 99);
  m.put("", 5);
  CHECK(m.get("", out));
  CHECK_EQ(out, 5);
}

TEST(contains_and_erase) {
  HashMap m;
  m.put("x", 1);
  m.put("y", 2);
  CHECK(m.contains("x"));
  CHECK(!m.contains("z"));
  CHECK(m.erase("x"));
  CHECK(!m.contains("x"));
  CHECK_EQ(m.size(), 1);
  CHECK(!m.erase("x"));
  CHECK(!m.erase("never"));
  CHECK_EQ(m.size(), 1);
  int out = 0;
  CHECK(m.get("y", out));
  CHECK_EQ(out, 2);
  m.put("x", 7);
  CHECK(m.get("x", out));
  CHECK_EQ(out, 7);
  CHECK_EQ(m.size(), 2);
}

TEST(collisions_share_a_bucket) {
  HashMap m;
  CHECK_EQ(m.bucketOf("Aa"), m.bucketOf("BB"));
  m.put("Aa", 1);
  m.put("BB", 2);
  int out = 0;
  CHECK(m.get("Aa", out)); CHECK_EQ(out, 1);
  CHECK(m.get("BB", out)); CHECK_EQ(out, 2);
  CHECK_EQ(m.size(), 2);
  CHECK(m.erase("Aa"));
  CHECK(!m.contains("Aa"));
  CHECK(m.get("BB", out)); CHECK_EQ(out, 2);
  std::string first, second;
  for (int i = 0; i < 100 && second.empty(); ++i) {
    std::string a = "k" + std::to_string(i);
    for (int j = i + 1; j < 100; ++j) {
      std::string b = "k" + std::to_string(j);
      if (oracleHash(a) % 8 == oracleHash(b) % 8) { first = a; second = b; break; }
    }
  }
  CHECK(!second.empty());
  HashMap n;
  CHECK_EQ(n.bucketOf(first), (int)(oracleHash(first) % 8));
  n.put(first, 10);
  n.put(second, 20);
  CHECK_EQ(n.bucketOf(first), n.bucketOf(second));
  CHECK(n.get(first, out)); CHECK_EQ(out, 10);
  CHECK(n.get(second, out)); CHECK_EQ(out, 20);
  n.put(first, 11);
  CHECK(n.get(second, out)); CHECK_EQ(out, 20);
  CHECK_EQ(n.size(), 2);
}

TEST(growth_threshold) {
  HashMap m;
  CHECK_EQ(m.bucketCount(), 8);
  for (int i = 0; i < 6; ++i) m.put("key" + std::to_string(i), i);
  CHECK_EQ(m.size(), 6);
  CHECK_EQ(m.bucketCount(), 8);
  m.put("key0", 100);
  CHECK_EQ(m.size(), 6);
  CHECK_EQ(m.bucketCount(), 8);
  m.put("key6", 6);
  CHECK_EQ(m.size(), 7);
  CHECK_EQ(m.bucketCount(), 16);
  CHECK(std::fabs(m.loadFactor() - 7.0 / 16.0) < 1e-9);
  int out = -1;
  for (int i = 0; i <= 6; ++i) {
    std::string key = "key" + std::to_string(i);
    CHECK_EQ(m.bucketOf(key), (int)(oracleHash(key) % 16));
    CHECK(m.get(key, out));
    CHECK_EQ(out, i == 0 ? 100 : i);
  }
}

TEST(rehash_keeps_every_entry) {
  HashMap m;
  const int n = 5000;
  for (int i = 0; i < n; ++i) {
    m.put("entry-" + std::to_string(i), i * 3);
    CHECK(m.loadFactor() <= 0.75 + 1e-12);
    int buckets = m.bucketCount();
    CHECK((buckets & (buckets - 1)) == 0);
  }
  CHECK_EQ(m.size(), n);
  int out = -1;
  for (int i = 0; i < n; ++i) {
    std::string key = "entry-" + std::to_string(i);
    CHECK(m.get(key, out));
    CHECK_EQ(out, i * 3);
    CHECK_EQ(m.bucketOf(key), (int)(oracleHash(key) % (std::size_t)m.bucketCount()));
  }
  CHECK(m.bucketCount() <= 2 * (int)(n / 0.75) + 16);
}

TEST(erase_many_keeps_the_rest) {
  HashMap m;
  const int n = 2000;
  for (int i = 0; i < n; ++i) m.put("e" + std::to_string(i), i);
  for (int i = 0; i < n; i += 2) CHECK(m.erase("e" + std::to_string(i)));
  CHECK_EQ(m.size(), n / 2);
  int out = -1;
  for (int i = 0; i < n; ++i) {
    std::string key = "e" + std::to_string(i);
    if (i % 2 == 0) CHECK(!m.contains(key));
    else { CHECK(m.get(key, out)); CHECK_EQ(out, i); }
  }
  CHECK(!m.erase("e0"));
  CHECK(!m.erase("e2000"));
  for (int i = 0; i < n; i += 4) m.put("e" + std::to_string(i), -i);
  CHECK_EQ(m.size(), n / 2 + n / 4);
  CHECK(m.get("e4", out)); CHECK_EQ(out, -4);
}

TEST(many_keys_is_fast) {
  HashMap m;
  const int n = 200000;
  for (int i = 0; i < n; ++i) m.put("item" + std::to_string(i), i);
  CHECK_EQ(m.size(), n);
  long long sum = 0;
  int out = 0;
  for (int i = 0; i < n; ++i) {
    CHECK(m.get("item" + std::to_string(i), out));
    sum += out;
  }
  CHECK_EQ(sum, (long long)(n - 1) * n / 2);
  CHECK(!m.contains("item200000"));
}

ACADEMY_MAIN()
