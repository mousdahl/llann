#include "platform/platform.hpp"
#include "test/test.hpp"

using namespace llann;
using namespace llann::test;

int main()
{
    llann::platform::initialize();

    assert(true, "Passing test");
    assert(false, "Failing test");
    return 0;
}
