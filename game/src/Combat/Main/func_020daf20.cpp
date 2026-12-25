#include <globaldefs.h>

// USA: SetSubScreenLayers_020daf20
extern "C" ARM void SetSubScreenLayers_020daf20(int layerMask) {
    volatile unsigned int* subDisplayControl = (volatile unsigned int*)0x4001000;
    *subDisplayControl = (*subDisplayControl & ~0x1f00) | (layerMask << 8);
}
