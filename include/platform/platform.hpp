// Platform dependant code for llann library

#ifdef _WIN32
#define PLATFORM_WINDOWS
#endif

#ifdef __linux__
#define PLATFORM_LINUX
#endif

#ifdef __APPLE__
#define PLATFORM_MAC
#endif

#if defined (PLATFORM_WINDOWS)
    #include "platform_windows.hpp"
#elif defined (PLATFORM_LINUX)
    #include "platform_linux.hpp"
#elif defined (PLATFORM_MAC)
    #include "platform_mac.hpp"        
#else   
    #error "Unsupported platform"
#endif