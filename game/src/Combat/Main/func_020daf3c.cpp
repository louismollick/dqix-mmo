#include <globaldefs.h>

// USA: SetMainScreenLayers_020daf3c
extern "C" ARM void SetMainScreenLayers_020daf3c(int layerMask) {
    volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
    *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | (layerMask << 8);
}
