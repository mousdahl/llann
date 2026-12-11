// Test header for llann library

#include <exception>
#include <string>

namespace llann::test {

class test_exception : public std::exception {
  std::string message;

public:
  test_exception(const std::string &msg = "Test failed") : message(msg) {}
  const char *what() const noexcept override;
};

class test_fixture {
  int _total_tests = 0;
  int _passed_tests = 0;

public:
  void register_test_suite(const char *suite_name);
  void register_test(const char *test_name, void (*test_function)());

  int total_tests() const { return _total_tests; }
  int passed_tests() const { return _passed_tests; }

  int report() const;
};

void assert(bool condition, const char *message);

} // namespace llann::test