#include <globaldefs.h>

// USA: SetSubWindowOutsideLayers_020e2b28
extern "C" ARM void SetSubWindowOutsideLayers_020e2b28(unsigned int layers, int isEffectEnabled) {
    volatile unsigned short* windowOutsideControl = (volatile unsigned short*)0x400104a;
    unsigned int windowOutside = (*windowOutsideControl & ~0x3f) | layers;
    if (isEffectEnabled) windowOutside |= 0x20;
    *windowOutsideControl = windowOutside;
}
