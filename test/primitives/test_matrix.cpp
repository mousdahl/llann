// Test TU for matrix primitive

#include "test/test.hpp"
#include "primitives/matrix.hpp"

using namespace llann;
using namespace llann::test;

namespace llann::test {

    void test_matrix() {
        register_test_suite("Matrix Tests");

        register_test("Constructor", []() {
            matrix m(3, 4);
            assert(m.rows() == 3, "Matrix should have 3 rows");
            assert(m.cols() == 4, "Matrix should have 4 columns");
            assert(m.data() != nullptr, "Matrix data pointer should not be null");
        });

        register_test("Copy Constructor", []() {
            matrix m1(2, 2);
            matrix m2 = m1;
            assert(m2.rows() == 2, "Matrix copy constructor should create a matrix with the same number of rows");
            assert(m2.cols() == 2, "Matrix copy constructor should create a matrix with the same number of columns");
            assert(m2.data() != nullptr, "Matrix data pointer should not be null");
        });

        register_test("Move Constructor", []() {
            matrix m1(3, 3);
            matrix m2 = std::move(m1);
            assert(m2.rows() == 3, "Matrix move constructor should create a matrix with the same number of rows");
            assert(m2.cols() == 3, "Matrix move constructor should create a matrix with the same number of columns");
            assert(m2.data() != nullptr, "Matrix data pointer should not be null");
            assert(m1.rows() == 0, "Moved-from matrix should have 0 rows");
            assert(m1.cols() == 0, "Moved-from matrix should have 0 columns");
            assert(m1.data() == nullptr, "Moved-from matrix data pointer should be null");
        });

        register_test("Copy Assignment", []() {
            matrix m1(2, 3);
            matrix m2(4, 5);
            m2 = m1;
            assert(m2.rows() == 2, "Matrix copy assignment should create a matrix with the same number of rows");
            assert(m2.cols() == 3, "Matrix copy assignment should create a matrix with the same number of columns");
            assert(m2.data() != nullptr, "Matrix data pointer should not be null");
        });

        register_test("Move Assignment", []() {
            matrix m1(3, 4);
            matrix m2(5, 6);
            m2 = std::move(m1);
            assert(m2.rows() == 3, "Matrix move assignment should create a matrix with the same number of rows");
            assert(m2.cols() == 4, "Matrix move assignment should create a matrix with the same number of columns");
            assert(m2.data() != nullptr, "Matrix data pointer should not be null");
            assert(m1.rows() == 0, "Moved-from matrix should have 0 rows");
            assert(m1.cols() == 0, "Moved-from matrix should have 0 columns");
            assert(m1.data() == nullptr, "Moved-from matrix data pointer should be null");
        });

        register_test("Element Access", []() {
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
    }
}