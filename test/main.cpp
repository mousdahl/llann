#include "platform/platform.hpp"

namespace llann::test {
    void test_vector();
    void test_matrix();
}

int main()
{
    llann::platform::initialize();

    llann::test::test_vector();
    llann::test::test_matrix();

    return 0;
}
