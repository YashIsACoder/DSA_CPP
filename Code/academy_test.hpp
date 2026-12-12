#pragma once
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace academy {

struct Failure { std::string message; };

struct Case { const char* name; void (*fn)(); };
inline std::vector<Case>& registry() { static std::vector<Case> cases; return cases; }
struct Registrar { Registrar(const char* name, void (*fn)()) { registry().push_back({name, fn}); } };

template <class T, class = void> struct Streamable : std::false_type {};
template <class T> struct Streamable<T, std::void_t<decltype(std::declval<std::ostream&>() << std::declval<const T&>())>> : std::true_type {};

inline std::string show(const std::string& value) { return "\"" + value + "\""; }
inline std::string show(const char* value) { return std::string("\"") + value + "\""; }
inline std::string show(bool value) { return value ? "true" : "false"; }
template <class T> std::string show(const std::vector<T>& values);
template <class A, class B> std::string show(const std::pair<A, B>& value);
template <class T> std::string show(const T& value) {
  if constexpr (Streamable<T>::value) { std::ostringstream out; out << value; return out.str(); }
  else return "<value>";
}
template <class T> std::string show(const std::vector<T>& values) {
  std::string out = "[";
  for (size_t i = 0; i < values.size(); ++i) { if (i) out += ", "; out += show(values[i]); if (i >= 40) { out += ", ..."; break; } }
  return out + "]";
}
template <class A, class B> std::string show(const std::pair<A, B>& value) { return "(" + show(value.first) + ", " + show(value.second) + ")"; }

inline std::string oneLine(std::string text) {
  for (char& c : text) if (c == '\n' || c == '\r' || c == '|') c = ' ';
  if (text.size() > 400) text = text.substr(0, 400) + "...";
  return text;
}

template <class A, class B> void checkEqual(const A& actual, const B& expected, const char* a, const char* b, const char* file, int line) {
  if (!(actual == expected))
    throw Failure{std::string(file) + ":" + std::to_string(line) + " expected " + a + " == " + b + ", got " + show(actual) + " vs " + show(expected)};
}

inline int runAll() {
  const char* onlyRaw = std::getenv("ACADEMY_ONLY_TESTS");
  const std::string only = onlyRaw ? "," + std::string(onlyRaw) + "," : "";
  for (const Case& test : registry()) {
    if (!only.empty() && only.find("," + std::string(test.name) + ",") == std::string::npos) continue;
    std::printf("@@START %s\n", test.name); std::fflush(stdout);
    try { test.fn(); std::cout.flush(); std::printf("\n@@PASS %s\n", test.name); }
    catch (const Failure& failure) { std::cout.flush(); std::printf("\n@@FAIL %s|%s\n", test.name, oneLine(failure.message).c_str()); }
    catch (const std::exception& error) { std::cout.flush(); std::printf("\n@@FAIL %s|threw std::exception: %s\n", test.name, oneLine(error.what()).c_str()); }
    catch (...) { std::cout.flush(); std::printf("\n@@FAIL %s|threw an unknown exception\n", test.name); }
    std::fflush(stdout);
  }
  std::printf("@@DONE\n"); std::fflush(stdout);
  return 0;
}

}  // namespace academy

#define TEST(name) \
  static void academy_test_##name(); \
  static academy::Registrar academy_registrar_##name(#name, academy_test_##name); \
  static void academy_test_##name()

#define CHECK(cond) do { if (!(cond)) throw academy::Failure{std::string(__FILE__) + ":" + std::to_string(__LINE__) + " check failed: " #cond}; } while (0)
#define CHECK_EQ(actual, expected) academy::checkEqual((actual), (expected), #actual, #expected, __FILE__, __LINE__)
#define CHECK_THROWS(expr, Ex) do { bool academy_threw = false; \
  try { (void)(expr); } catch (const Ex&) { academy_threw = true; } catch (...) { throw academy::Failure{std::string(__FILE__) + ":" + std::to_string(__LINE__) + " " #expr " threw the wrong exception type"}; } \
  if (!academy_threw) throw academy::Failure{std::string(__FILE__) + ":" + std::to_string(__LINE__) + " expected " #expr " to throw " #Ex}; } while (0)
#define ACADEMY_MAIN() int main() { return academy::runAll(); }
