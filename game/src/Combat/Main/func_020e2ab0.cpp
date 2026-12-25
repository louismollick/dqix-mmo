#include <globaldefs.h>

// USA: SetSubWindow0InsideLayers_020e2ab0
extern "C" ARM void SetSubWindow0InsideLayers_020e2ab0(int layers, int isEffectEnabled) {
    volatile unsigned short* windowInsideControl = (volatile unsigned short*)0x4001048;
    int windowInside = (*windowInsideControl & ~0x3f) | layers;
    if (isEffectEnabled) windowInside |= 0x20;
    *windowInsideControl = windowInside;
}
