// Test header for llann library
#include <iostream>

namespace llann::test {
    void assert(bool condition, const char* message)
    {
        std::ostream& output = condition ? std::cout : std::cerr;
        output << (condition ? "✅ : " : "❌ : ")
               << message <<  std::endl;
        if (!condition) {
            exit(1);
        }
    }
}