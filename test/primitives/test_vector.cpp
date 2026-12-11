// Test translation unit for vector class

#include <stdexcept>
#include <utility>

#include "primitives/vector.hpp"
#include "test/test.hpp"

using namespace llann;
using namespace llann::test;

namespace llann::test {

void test_vector(llann::test::test_fixture &fixture) {
  fixture.register_test_suite("Vector Tests");

  fixture.register_test("Constructor", []() {
    vector v(5);
    assert(v.size() == 5, "Vector size should be 5");
    assert(v.data() != nullptr, "Vector data pointer should not be null");
  });

  fixture.register_test("Initializer List Constructor", []() {
    vector v{1.0, 2.0, 3.0};
    assert(v.size() == 3, "Vector size should be 3");
    assert(v.data() != nullptr, "Vector data pointer should not be null");
    assert(v[0] == 1.0, "Element at index 0 should be 1.0");
    assert(v[1] == 2.0, "Element at index 1 should be 2.0");
    assert(v[2] == 3.0, "Element at index 2 should be 3.0");
  });

  fixture.register_test("Initializer List Constructor Empty", []() {
    try {
      vector v{};
      assert(false, "Expected std::invalid_argument");
    } catch (const std::invalid_argument &e) {
      assert(true, "Expected std::invalid_argument");
    }
  });

  fixture.register_test("Copy Constructor", []() {
    vector v1(3);
    vector v2 = v1;
    assert(v2.size() == 3,
           "Vector copy constructor should create a vector of the same size");
    assert(v2.data() != nullptr, "Vector data pointer should not be null");
  });

  fixture.register_test("Move Constructor", []() {
    vector v1(4);
    vector v2 = std::move(v1);
    assert(v2.size() == 4,
           "Vector move constructor should create a vector of the same size");
    assert(v2.data() != nullptr, "Vector data pointer should not be null");
    assert(v1.size() == 0, "Moved-from vector should have size 0");
    assert(v1.data() == nullptr,
           "Moved-from vector data pointer should be null");
  });

  fixture.register_test("Copy Assignment", []() {
    vector v1(2);
    vector v2(5);
    v2 = v1;
    assert(v2.size() == 2,
           "Vector copy assignment should create a vector of the same size");
    assert(v2.data() != nullptr, "Vector data pointer should not be null");
  });

  fixture.register_test("Move Assignment", []() {
    vector v1(6);
    vector v2(3);
    v2 = std::move(v1);
    assert(v2.size() == 6,
           "Vector move assignment should create a vector of the same size");
    assert(v2.data() != nullptr, "Vector data pointer should not be null");
    assert(v1.size() == 0, "Moved-from vector should have size 0");
    assert(v1.data() == nullptr,
           "Moved-from vector data pointer should be null");
  });

  fixture.register_test("Element Access", []() {
    vector v(3);
    v.data()[0] = 1.0;
    v.data()[1] = 2.0;
    v.data()[2] = 3.0;
    assert(v[0] == 1.0, "Element at index 0 should be 1.0");
    assert(v[1] == 2.0, "Element at index 1 should be 2.0");
    assert(v[2] == 3.0, "Element at index 2 should be 3.0");
  });

  fixture.register_test("Set Element", []() {
    vector v(3);
    v.set(0, 4.0);
    v.set(1, 5.0);
    v.set(2, 6.0);
    assert(v[0] == 4.0, "Element at index 0 should be 4.0");
    assert(v[1] == 5.0, "Element at index 1 should be 5.0");
    assert(v[2] == 6.0, "Element at index 2 should be 6.0");
  });
}

} // namespace llann::test