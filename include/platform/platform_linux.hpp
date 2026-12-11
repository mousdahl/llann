
#if defined(PLATFORM_LINUX)
#include <locale.h>
namespace llann::platform {
void initialize() { setlocale(LC_ALL, ""); }
} // namespace llann::platform
#endif