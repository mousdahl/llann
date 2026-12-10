// Math function tests

#include "test/test.hpp"
#include "primitives/math.hpp"

using namespace llann;
using namespace llann::test;

namespace llann::test {

    void test_math() {
        register_test_suite("Math Function Tests");

        register_test("Dot Product", []() {
            vector a(3);
            vector b(3);
            a.data()[0] = 1.0; a.data()[1] = 2.0; a.data()[2] = 3.0;
            b.data()[0] = 4.0; b.data()[1] = 5.0; b.data()[2] = 6.0;

            double result = dot(a, b);
            assert(result == 32.0, "Dot product of vectors should be 32.0");
        });

        register_test("Matrix Multiplication", []() {
            matrix A(2, 3);
            matrix B(3, 2);

            // Initialize A
            A.data()[0] = 1.0; A.data()[1] = 2.0; A.data()[2] = 3.0;
            A.data()[3] = 4.0; A.data()[4] = 5.0; A.data()[5] = 6.0;

            // Initialize B
            B.data()[0] = 7.0; B.data()[1] = 8.0;
            B.data()[2] = 9.0; B.data()[3] = 10.0;
            B.data()[4] = 11.0; B.data()[5] = 12.0;

            matrix C = multiply(A, B);

            assert(C.rows() == 2, "Resulting matrix should have 2 rows");
            assert(C.cols() == 2, "Resulting matrix should have 2 columns");
            assert(C.data()[0] == 58.0, "C[0][0] should be 58.0");
            assert(C.data()[1] == 64.0, "C[0][1] should be 64.0");
            assert(C.data()[2] == 139.0, "C[1][0] should be 139.0");
            assert(C.data()[3] == 154.0, "C[1][1] should be 154.0");
        });
    }
}