#include "platform/platform.hpp"

namespace llann::test {
    void test_vector();
    void test_matrix();
    void test_math();
}

int main()
{
    llann::platform::initialize();

    llann::test::test_vector();
    llann::test::test_matrix();
    llann::test::test_math();

    return 0;
}
