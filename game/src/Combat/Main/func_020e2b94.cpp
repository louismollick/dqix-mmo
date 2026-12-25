#include <globaldefs.h>

// USA: WriteMainDisplayWindows_020e2b94
extern "C" ARM void WriteMainDisplayWindows_020e2b94(int enabledWindows) {
    volatile unsigned int* displayControl = (volatile unsigned int*)0x4000000;
    *displayControl = (*displayControl & ~0xe000) | (enabledWindows << 13);
}
