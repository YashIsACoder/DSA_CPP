#include "academy_test.hpp"
#include <algorithm>
#include <atomic>
#include <string>
#include <thread>
#include <type_traits>
#include <vector>
#include "Singleton.hpp"

TEST(same_address_every_time) {
  Logger& a = Logger::instance();
  Logger& b = Logger::instance();
  CHECK(&a == &b);
}

TEST(cannot_be_copied_or_moved) {
  CHECK(!std::is_copy_constructible<Logger>::value);
  CHECK(!std::is_copy_assignable<Logger>::value);
  CHECK(!std::is_move_constructible<Logger>::value);
  CHECK(!std::is_move_assignable<Logger>::value);
}

TEST(constructor_is_private) {
  CHECK(!std::is_default_constructible<Logger>::value);
}

TEST(log_records_in_order) {
  Logger& log = Logger::instance();
  log.clear();
  log.log("one");
  log.log("two");
  log.log("three");
  CHECK_EQ(log.entries(), (std::vector<std::string>{"one", "two", "three"}));
}

TEST(clear_empties) {
  Logger& log = Logger::instance();
  log.log("x");
  log.clear();
  CHECK(log.entries().empty());
  log.log("after");
  CHECK_EQ(log.entries().size(), (size_t)1);
  log.clear();
}

TEST(eight_threads_get_one_instance) {
  std::vector<Logger*> seen(8, nullptr);
  std::atomic<bool> go(false);
  std::vector<std::thread> threads;
  for (int t = 0; t < 8; ++t)
    threads.emplace_back([&, t] { while (!go) std::this_thread::yield(); seen[t] = &Logger::instance(); });
  go = true;
  for (auto& th : threads) th.join();
  for (int t = 0; t < 8; ++t) CHECK(seen[t] == &Logger::instance());
}

TEST(eight_threads_log_without_losing_entries) {
  Logger::instance().clear();
  std::atomic<bool> go(false);
  std::vector<std::thread> threads;
  for (int t = 0; t < 8; ++t)
    threads.emplace_back([&, t] {
      while (!go) std::this_thread::yield();
      for (int i = 0; i < 500; ++i) Logger::instance().log("t" + std::to_string(t) + ":" + std::to_string(i));
    });
  go = true;
  for (auto& th : threads) th.join();
  CHECK_EQ(Logger::instance().entries().size(), (size_t)4000);
}

TEST(per_thread_order_is_kept) {
  const std::vector<std::string>& all = Logger::instance().entries();
  // continues from the previous test: 8 threads x 500 entries
  CHECK_EQ(all.size(), (size_t)4000);
  for (int t = 0; t < 8; ++t) {
    int next = 0;
    std::string prefix = "t" + std::to_string(t) + ":";
    for (const std::string& e : all) {
      if (e.compare(0, prefix.size(), prefix) != 0) continue;
      CHECK_EQ(e, prefix + std::to_string(next));
      ++next;
    }
    CHECK_EQ(next, 500);
  }
  Logger::instance().clear();
}

ACADEMY_MAIN()
