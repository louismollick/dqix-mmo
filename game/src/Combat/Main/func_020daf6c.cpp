#include <globaldefs.h>

// USA: ReadMainScreenLayers_020daf6c
extern "C" ARM int ReadMainScreenLayers_020daf6c(void) {
    volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
    return (*mainDisplayControl & 0x1f00) >> 8;
}
