#include "platform/platform.hpp"
#include "test/test.hpp"

namespace llann::test {
void test_vector(llann::test::test_fixture &fixture);
void test_matrix(llann::test::test_fixture &fixture);
void test_math(llann::test::test_fixture &fixture);
} // namespace llann::test

int main() {
  llann::platform::initialize();

  llann::test::test_fixture fixture;

  llann::test::test_vector(fixture);
  llann::test::test_matrix(fixture);
  llann::test::test_math(fixture);

  int result = fixture.report();

  return result;
}
