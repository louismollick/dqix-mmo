#include <globaldefs.h>

// USA: SetMainWindow0InsideLayers_020e2b00
extern "C" ARM void SetMainWindow0InsideLayers_020e2b00(unsigned int layers, int isEffectEnabled) {
    volatile unsigned short* windowInsideControl = (volatile unsigned short*)0x4000048;
    unsigned int windowInside = (*windowInsideControl & ~0x3f) | layers;
    if (isEffectEnabled) windowInside |= 0x20;
    *windowInsideControl = windowInside;
}
