#include <iostream>

#include "test/test.hpp"

namespace llann::test {

const char *test_exception::what() const noexcept { return message.c_str(); }

void test_fixture::register_test_suite(const char *suite_name) {
  std::cout << "\033[1m" << suite_name << "\033[0m" << std::endl;
}

void test_fixture::register_test(const char *test_name,
                                 void (*test_function)()) {
  std::cout << "   " << test_name << std::endl;
  try {
    _total_tests++;
    test_function();
    _passed_tests++;
  } catch (const test_exception &e) {
    std::cerr << "        🔴 : " << e.what() << std::endl;
  } catch (const std::exception &e) {
    std::cerr << "        🔴 : Exception occurred: " << e.what() << std::endl;
  } catch (...) {
    std::cerr << "        🔴 : Unknown exception occurred" << std::endl;
  }
}

int test_fixture::report() const {
  std::cout << "\n🟨 Total Tests : " << _total_tests << std::endl;
  std::cout << "🟢 Passed Tests: " << _passed_tests << std::endl;
  std::cout << "🔴 Failed Tests: " << _total_tests - _passed_tests << std::endl;

  return (_total_tests == _passed_tests) ? 0 : 1;
}

void assert(bool condition, const char *message) {
  if (!condition) {
    throw test_exception(message);
  }

  std::cout << "        🟢 : " << message << std::endl;
}

} // namespace llann::test