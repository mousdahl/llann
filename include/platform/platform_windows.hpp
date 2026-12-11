
#if defined(PLATFORM_WINDOWS)
#include <windows.h>
namespace llann::platform {
void initialize() {
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
}
} // namespace llann::platform
#endif