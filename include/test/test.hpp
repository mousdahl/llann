// Test header for llann library
#include <iostream>

namespace llann::test {
    
    class test_exception : public std::exception {
        std::string message;

    public:
        test_exception(const std::string& msg = "Test failed") : message(msg) {}
        const char* what() const noexcept override {
            return message.c_str();
        }
    };

    inline void assert(bool condition, const char* message)
    {
        if (!condition) {
            throw test_exception(message);
        }

        std::cout << "        ✅ : " << message << std::endl;
    }

    inline void register_test_suite(const char* suite_name)
    {
        std::cout << "\033[1m" << suite_name << "\033[0m" << std::endl;
    }

    inline void register_test(const char* test_name, void (*test_function)())
    {
        std::cout << "   " << test_name << std::endl;
        try {
            test_function();
        } catch (const test_exception& e) {
            std::cerr << "        ❌ : " << e.what() << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "        ❌ : Exception occurred: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "        ❌ : Unknown exception occurred" << std::endl;
        }
    }
}