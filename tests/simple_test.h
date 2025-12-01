#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

namespace SimpleTest {
  struct TestResult {
    std::string name;
    bool passed;
    std::string message;
  };

  static std::vector<TestResult> results;

  inline void assert_true(bool condition, const std::string& message) {
    if (!condition) {
      throw std::runtime_error(message);
    }
  }

  template <typename T>
  inline void assert_equal(const T& expected, const T& actual, const std::string& message) {
    if (expected != actual) {
      throw std::runtime_error(message + " (expected != actual)");
    }
  }

  // Specialization for const char* to std::string comparison
  inline void assert_equal(const char* expected, const std::string& actual, const std::string& message) {
    if (expected != actual) {
      throw std::runtime_error(message + " (expected != actual)");
    }
  }

  // Specialization for std::string to const char* comparison
  inline void assert_equal(const std::string& expected, const char* actual, const std::string& message) {
    if (expected != actual) {
      throw std::runtime_error(message + " (expected != actual)");
    }
  }

  class Test {
  public:
    explicit Test(const std::string& name) : name_(name) {}

    bool run() {
      try {
        execute();
        results.push_back({name_, true, ""});
        std::cout << "✓ " << name_ << std::endl;
        return true;
      } catch (const std::exception& e) {
        results.push_back({name_, false, e.what()});
        std::cout << "✗ " << name_ << ": " << e.what() << std::endl;
        return false;
      }
    }

    virtual void execute() = 0;
    virtual ~Test() = default;

  private:
    std::string name_;
  };

  inline int run_all_tests() {
    int passed = 0, failed = 0;
    for (const auto& result : results) {
      if (result.passed) {
        passed++;
      } else {
        failed++;
      }
    }
    std::cout << "\n" << passed << " passed, " << failed << " failed" << std::endl;
    return failed;
  }
}

#define TEST(name) \
  class name##_Test : public SimpleTest::Test { \
  public: \
    name##_Test() : SimpleTest::Test(#name) {} \
    void execute() override; \
  }; \
  static name##_Test name##_instance; \
  void name##_Test::execute()

#define ASSERT_TRUE(cond, msg) SimpleTest::assert_true((cond), (msg))
#define ASSERT_EQ(exp, act, msg) SimpleTest::assert_equal((exp), (act), (msg))
