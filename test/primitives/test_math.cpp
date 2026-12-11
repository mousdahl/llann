// Math function tests

#include "primitives/math.hpp"
#include "test/test.hpp"

using namespace llann;
using namespace llann::test;

namespace llann::test {

void test_math(llann::test::test_fixture &fixture) {
  fixture.register_test_suite("Math Function Tests");

  fixture.register_test("Dot Product", []() {
    vector a(3);
    vector b(3);
    a.data()[0] = 1.0;
    a.data()[1] = 2.0;
    a.data()[2] = 3.0;
    b.data()[0] = 4.0;
    b.data()[1] = 5.0;
    b.data()[2] = 6.0;

    double result = dot(a, b);
    assert(result == 32.0, "Dot product of vectors should be 32.0");
  });

  fixture.register_test("Matrix Multiplication", []() {
    matrix A(2, 3);
    matrix B(3, 2);

    // Initialize A
    A.data()[0] = 1.0;
    A.data()[1] = 2.0;
    A.data()[2] = 3.0;
    A.data()[3] = 4.0;
    A.data()[4] = 5.0;
    A.data()[5] = 6.0;

    // Initialize B
    B.data()[0] = 7.0;
    B.data()[1] = 8.0;
    B.data()[2] = 9.0;
    B.data()[3] = 10.0;
    B.data()[4] = 11.0;
    B.data()[5] = 12.0;

    matrix C = multiply(A, B);

    assert(C.rows() == 2, "Resulting matrix should have 2 rows");
    assert(C.cols() == 2, "Resulting matrix should have 2 columns");
    assert(C.data()[0] == 58.0, "C[0][0] should be 58.0");
    assert(C.data()[1] == 64.0, "C[0][1] should be 64.0");
    assert(C.data()[2] == 139.0, "C[1][0] should be 139.0");
    assert(C.data()[3] == 154.0, "C[1][1] should be 154.0");
  });

  fixture.register_test("Matrix Scalar Multiplication", []() {
    matrix A(2, 2);
    A.data()[0] = 1.0;
    A.data()[1] = 2.0;
    A.data()[2] = 3.0;
    A.data()[3] = 4.0;

    double scalar = 2.0;
    matrix C = multiply(A, scalar);

    assert(C.rows() == 2, "Resulting matrix should have 2 rows");
    assert(C.cols() == 2, "Resulting matrix should have 2 columns");
    assert(C.data()[0] == 2.0, "C[0][0] should be 2.0");
    assert(C.data()[1] == 4.0, "C[0][1] should be 4.0");
    assert(C.data()[2] == 6.0, "C[1][0] should be 6.0");
    assert(C.data()[3] == 8.0, "C[1][1] should be 8.0");
  });

  fixture.register_test("Matrix Determinant", []() {
    matrix A(2, 2);
    A.data()[0] = 1.0;
    A.data()[1] = 2.0;
    A.data()[2] = 3.0;
    A.data()[3] = 4.0;

    double det = determinant(A);
    assert(det == -2.0, "Determinant of matrix should be -2.0");
  });

  fixture.register_test("Matrix Vector Multiplication", []() {
    matrix A(2, 3);
    vector v(3);

    // Initialize A
    A.data()[0] = 1.0;
    A.data()[1] = 2.0;
    A.data()[2] = 3.0;
    A.data()[3] = 4.0;
    A.data()[4] = 5.0;
    A.data()[5] = 6.0;

    // Initialize v
    v.data()[0] = 7.0;
    v.data()[1] = 8.0;
    v.data()[2] = 9.0;

    vector result = multiply(A, v);

    assert(result.size() == 2, "Resulting vector should have size 2");
    assert(result.data()[0] == 50.0, "Result[0] should be 50.0");
    assert(result.data()[1] == 122.0, "Result[1] should be 122.0");
  });
}
} // namespace llann::test