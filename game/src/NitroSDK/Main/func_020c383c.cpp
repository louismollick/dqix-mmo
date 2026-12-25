#include <globaldefs.h>

// USA: SetVCounterMatchLine_020c383c
extern "C" ARM void SetVCounterMatchLine_020c383c(int line) {
    volatile unsigned short* dispstat = (volatile unsigned short*)0x4000004;
    *dispstat = (*dispstat & 0x3f) | ((line & 0xff) << 8) | ((line & 0x100) >> 1);
}
