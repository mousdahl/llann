// Test translation unit for vector class
#include "test/test.hpp"
#include "primitives/vector.hpp"

using namespace llann;
using namespace llann::test;

namespace llann::test {

    void test_vector() {
        register_test_suite("Vector Tests");

        register_test("Constructor", []() {
            vector v(5);
            assert(v.size() == 5, "Vector size should be 5");
            assert(v.data() != nullptr, "Vector data pointer should not be null");
        });
 
        register_test("Copy Constructor", []() {
            vector v1(3);
            vector v2 = v1;
            assert(v2.size() == 3, "Vector copy constructor should create a vector of the same size");
            assert(v2.data() != nullptr, "Vector data pointer should not be null");
        });

        register_test("Move Constructor", []() {
            vector v1(4);
            vector v2 = std::move(v1);
            assert(v2.size() == 4, "Vector move constructor should create a vector of the same size");
            assert(v2.data() != nullptr, "Vector data pointer should not be null");
            assert(v1.size() == 0, "Moved-from vector should have size 0");
            assert(v1.data() == nullptr, "Moved-from vector data pointer should be null");
        });

        register_test("Copy Assignment", []() {
            vector v1(2);
            vector v2(5);
            v2 = v1;
            assert(v2.size() == 2, "Vector copy assignment should create a vector of the same size");
            assert(v2.data() != nullptr, "Vector data pointer should not be null");
        });

        register_test("Move Assignment", []() {
            vector v1(6);
            vector v2(3);
            v2 = std::move(v1);
            assert(v2.size() == 6, "Vector move assignment should create a vector of the same size");
            assert(v2.data() != nullptr, "Vector data pointer should not be null");
            assert(v1.size() == 0, "Moved-from vector should have size 0");
            assert(v1.data() == nullptr, "Moved-from vector data pointer should be null");
        });

        register_test("Element Access", []() {
            vector v(3);
            v.data()[0] = 1.0;
            v.data()[1] = 2.0;
            v.data()[2] = 3.0;
            assert(v[0] == 1.0, "Element at index 0 should be 1.0");
            assert(v[1] == 2.0, "Element at index 1 should be 2.0");
            assert(v[2] == 3.0, "Element at index 2 should be 3.0");
        });
    }

}