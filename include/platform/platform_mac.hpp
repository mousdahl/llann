
#if defined(PLATFORM_MAC)
#include <locale.h>
namespace llann::platform {
void initialize() { setlocale(LC_ALL, ""); }
} // namespace llann::platform
#endif