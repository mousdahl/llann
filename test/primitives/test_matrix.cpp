// Test TU for matrix primitive

#include <stdexcept>
#include <utility>

#include "primitives/matrix.hpp"
#include "test/test.hpp"

using namespace llann;
using namespace llann::test;

namespace llann::test {

void test_matrix(llann::test::test_fixture &fixture) {
  fixture.register_test_suite("Matrix Tests");

  fixture.register_test("Constructor", []() {
    matrix m(3, 4);
    assert(m.rows() == 3, "Matrix should have 3 rows");
    assert(m.cols() == 4, "Matrix should have 4 columns");
    assert(m.data() != nullptr, "Matrix data pointer should not be null");
  });

  fixture.register_test("Initializer List Constructor", []() {
    matrix m{{1.0, 2.0}, {3.0, 4.0}};
    assert(m.rows() == 2, "Matrix should have 2 rows");
    assert(m.cols() == 2, "Matrix should have 2 columns");
    assert(m.data() != nullptr, "Matrix data pointer should not be null");
    assert(m(0, 0) == 1.0, "Element at (0, 0) should be 1.0");
    assert(m(0, 1) == 2.0, "Element at (0, 1) should be 2.0");
    assert(m(1, 0) == 3.0, "Element at (1, 0) should be 3.0");
    assert(m(1, 1) == 4.0, "Element at (1, 1) should be 4.0");
  });

  fixture.register_test("Initializer List Constructor Empty", []() {
    try {
      matrix m{{}};
      assert(false, "Expected std::invalid_argument");
    } catch (const std::invalid_argument &e) {
      assert(true, "Expected std::invalid_argument");
    }
  });

  fixture.register_test("Copy Constructor", []() {
    matrix m1(2, 2);
    matrix m2 = m1;
    assert(m2.rows() == 2, "Matrix copy constructor should create a matrix "
                           "with the same number of rows");
    assert(m2.cols() == 2, "Matrix copy constructor should create a matrix "
                           "with the same number of columns");
    assert(m2.data() != nullptr, "Matrix data pointer should not be null");
  });

  fixture.register_test("Move Constructor", []() {
    matrix m1(3, 3);
    matrix m2 = std::move(m1);
    assert(m2.rows() == 3, "Matrix move constructor should create a matrix "
                           "with the same number of rows");
    assert(m2.cols() == 3, "Matrix move constructor should create a matrix "
                           "with the same number of columns");
    assert(m2.data() != nullptr, "Matrix data pointer should not be null");
    assert(m1.rows() == 0, "Moved-from matrix should have 0 rows");
    assert(m1.cols() == 0, "Moved-from matrix should have 0 columns");
    assert(m1.data() == nullptr,
           "Moved-from matrix data pointer should be null");
  });

  fixture.register_test("Copy Assignment", []() {
    matrix m1(2, 3);
    matrix m2(4, 5);
    m2 = m1;
    assert(m2.rows() == 2, "Matrix copy assignment should create a matrix with "
                           "the same number of rows");
    assert(m2.cols() == 3, "Matrix copy assignment should create a matrix with "
                           "the same number of columns");
    assert(m2.data() != nullptr, "Matrix data pointer should not be null");
  });

  fixture.register_test("Move Assignment", []() {
    matrix m1(3, 4);
    matrix m2(5, 6);
    m2 = std::move(m1);
    assert(m2.rows() == 3, "Matrix move assignment should create a matrix with "
                           "the same number of rows");
    assert(m2.cols() == 4, "Matrix move assignment should create a matrix with "
                           "the same number of columns");
    assert(m2.data() != nullptr, "Matrix data pointer should not be null");
    assert(m1.rows() == 0, "Moved-from matrix should have 0 rows");
    assert(m1.cols() == 0, "Moved-from matrix should have 0 columns");
    assert(m1.data() == nullptr,
           "Moved-from matrix data pointer should be null");
  });

  fixture.register_test("Element Access", []() {
    matrix m(2, 2);
    m.data()[0] = 1.0;
    m.data()[1] = 2.0;
    m.data()[2] = 3.0;
    m.data()[3] = 4.0;
    assert(m(0, 0) == 1.0, "Element at (0, 0) should be 1.0");
    assert(m(0, 1) == 2.0, "Element at (0, 1) should be 2.0");
    assert(m(1, 0) == 3.0, "Element at (1, 0) should be 3.0");
    assert(m(1, 1) == 4.0, "Element at (1, 1) should be 4.0");
  });

  fixture.register_test("Identity Matrix", []() {
    int size = 3;
    matrix identity_matrix = matrix::identity(size);
    for (int i = 0; i < size; ++i) {
      for (int j = 0; j < size; ++j) {
        if (i == j) {
          assert(identity_matrix(i, j) == 1.0,
                 "Diagonal elements of identity matrix should be 1.0");
        } else {
          assert(identity_matrix(i, j) == 0.0,
                 "Off-diagonal elements of identity matrix should be 0.0");
        }
      }
    }
  });

  fixture.register_test("Set Element", []() {
    matrix m(2, 2);
    m.set(0, 0, 5.0);
    m.set(0, 1, 6.0);
    m.set(1, 0, 7.0);
    m.set(1, 1, 8.0);
    assert(m(0, 0) == 5.0, "Element at (0, 0) should be 5.0");
    assert(m(0, 1) == 6.0, "Element at (0, 1) should be 6.0");
    assert(m(1, 0) == 7.0, "Element at (1, 0) should be 7.0");
    assert(m(1, 1) == 8.0, "Element at (1, 1) should be 8.0");
  });
}
} // namespace llann::test