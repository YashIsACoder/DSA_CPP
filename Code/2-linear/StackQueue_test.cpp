#include "academy_test.hpp"
#include <stdexcept>
#include <string>
#include <vector>

#include "StackQueue.hpp"

TEST(stack_push_top_pop) {
  Stack<int> s;
  CHECK(s.empty());
  CHECK_EQ(s.size(), 0);
  s.push(1); s.push(2); s.push(3);
  CHECK_EQ(s.size(), 3);
  CHECK_EQ(s.top(), 3);
  s.pop();
  CHECK_EQ(s.top(), 2);
  CHECK_EQ(s.size(), 2);
  s.top() = 20;
  CHECK_EQ(s.top(), 20);
  s.pop(); s.pop();
  CHECK(s.empty());
  s.push(7);
  CHECK_EQ(s.top(), 7);
  CHECK(!s.empty());
}

TEST(stack_empty_throws) {
  Stack<int> s;
  CHECK_THROWS(s.pop(), std::out_of_range);
  CHECK_THROWS(s.top(), std::out_of_range);
  s.push(1);
  s.pop();
  CHECK_THROWS(s.top(), std::out_of_range);
  CHECK_THROWS(s.pop(), std::out_of_range);
  CHECK_EQ(s.size(), 0);
}

TEST(stack_works_with_strings) {
  Stack<std::string> s;
  s.push("a");
  s.push(std::string("bc"));
  CHECK_EQ(s.top(), std::string("bc"));
  s.pop();
  CHECK_EQ(s.top(), std::string("a"));
  Stack<std::vector<int>> nested;
  nested.push({1, 2, 3});
  CHECK_EQ(nested.top().size(), (std::size_t)3);
}

TEST(ring_fifo_order) {
  RingQueue<int> q;
  CHECK(q.empty());
  CHECK_EQ(q.capacity(), 4);
  q.push(1); q.push(2); q.push(3);
  CHECK_EQ(q.size(), 3);
  CHECK_EQ(q.front(), 1);
  q.pop();
  CHECK_EQ(q.front(), 2);
  CHECK_EQ(q.size(), 2);
  q.front() = 20;
  CHECK_EQ(q.front(), 20);
  q.pop();
  CHECK_EQ(q.front(), 3);
  q.pop();
  CHECK(q.empty());
}

TEST(ring_wraps_around_without_growing) {
  RingQueue<int> q;
  for (int i = 1; i <= 4; ++i) q.push(i);
  CHECK_EQ(q.capacity(), 4);
  q.pop(); q.pop();
  q.push(5); q.push(6);
  CHECK_EQ(q.capacity(), 4);
  CHECK_EQ(q.size(), 4);
  const int expected[] = {3, 4, 5, 6};
  for (int value : expected) { CHECK_EQ(q.front(), value); q.pop(); }
  CHECK(q.empty());
  int next = 0, expectFront = 0;
  for (int round = 0; round < 200; ++round) {
    q.push(next++); q.push(next++); q.push(next++);
    for (int k = 0; k < 3; ++k) { CHECK_EQ(q.front(), expectFront); ++expectFront; q.pop(); }
    CHECK_EQ(q.capacity(), 4);
  }
}

TEST(ring_grows_keeping_order) {
  RingQueue<int> q;
  for (int i = 1; i <= 4; ++i) q.push(i);
  q.pop(); q.pop();
  q.push(5); q.push(6);
  q.push(7);
  CHECK_EQ(q.capacity(), 8);
  CHECK_EQ(q.size(), 5);
  for (int value = 3; value <= 7; ++value) { CHECK_EQ(q.front(), value); q.pop(); }
  RingQueue<int> r;
  int next = 0, expectFront = 0;
  for (int i = 0; i < 1000; ++i) {
    r.push(next++); r.push(next++);
    CHECK_EQ(r.front(), expectFront);
    ++expectFront;
    r.pop();
    CHECK(r.capacity() >= r.size());
  }
  while (!r.empty()) { CHECK_EQ(r.front(), expectFront); ++expectFront; r.pop(); }
  CHECK_EQ(expectFront, next);
  RingQueue<std::string> words;
  for (int i = 0; i < 20; ++i) words.push(std::to_string(i));
  words.pop();
  for (int i = 20; i < 40; ++i) words.push(std::to_string(i));
  for (int i = 1; i < 40; ++i) { CHECK_EQ(words.front(), std::to_string(i)); words.pop(); }
}

TEST(ring_empty_throws) {
  RingQueue<int> q;
  CHECK_THROWS(q.pop(), std::out_of_range);
  CHECK_THROWS(q.front(), std::out_of_range);
  q.push(1);
  q.pop();
  CHECK_THROWS(q.front(), std::out_of_range);
  CHECK_THROWS(q.pop(), std::out_of_range);
  CHECK_EQ(q.size(), 0);
}

TEST(big_workload_is_linear) {
  Stack<int> s;
  for (int i = 0; i < 300000; ++i) s.push(i);
  long long sum = 0;
  while (!s.empty()) { sum += s.top(); s.pop(); }
  CHECK_EQ(sum, 299999LL * 300000LL / 2);
  RingQueue<int> q;
  for (int i = 0; i < 300000; ++i) q.push(i);
  for (int i = 0; i < 300000; ++i) { CHECK_EQ(q.front(), i); q.pop(); }
  int next = 0, expectFront = 0;
  for (int i = 0; i < 300000; ++i) {
    q.push(next++); q.push(next++);
    CHECK_EQ(q.front(), expectFront); ++expectFront; q.pop();
  }
  CHECK_EQ(q.size(), 300000);
}

TEST(eval_rpn_basic) {
  CHECK_EQ(evalRPN({"2", "1", "+", "3", "*"}), 9);
  CHECK_EQ(evalRPN({"4", "13", "5", "/", "+"}), 6);
  CHECK_EQ(evalRPN({"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"}), 22);
  CHECK_EQ(evalRPN({"7", "-2", "/"}), -3);
  CHECK_EQ(evalRPN({"5"}), 5);
  CHECK_EQ(evalRPN({"3", "-4", "*"}), -12);
  CHECK_EQ(evalRPN({"1", "2", "-"}), -1);
}

TEST(eval_rpn_errors) {
  CHECK_THROWS(evalRPN(std::vector<std::string>{}), std::invalid_argument);
  CHECK_THROWS(evalRPN(std::vector<std::string>{"+"}), std::invalid_argument);
  CHECK_THROWS(evalRPN(std::vector<std::string>{"1", "+"}), std::invalid_argument);
  CHECK_THROWS(evalRPN(std::vector<std::string>{"1", "2"}), std::invalid_argument);
  CHECK_THROWS(evalRPN(std::vector<std::string>{"1", "0", "/"}), std::invalid_argument);
  CHECK_THROWS(evalRPN(std::vector<std::string>{"1", "x", "+"}), std::invalid_argument);
  CHECK_THROWS(evalRPN(std::vector<std::string>{"abc"}), std::invalid_argument);
}

ACADEMY_MAIN()
