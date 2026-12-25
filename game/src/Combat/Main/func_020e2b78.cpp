#include <globaldefs.h>

// USA: WriteSubDisplayWindows_020e2b78
extern "C" ARM void WriteSubDisplayWindows_020e2b78(int enabledWindows) {
    volatile unsigned int* displayControl = (volatile unsigned int*)0x4001000;
    *displayControl = (*displayControl & ~0xe000) | (enabledWindows << 13);
}
