#include <globaldefs.h>

// USA: SetMainWindow1InsideLayers_020e2ad8
extern "C" ARM void SetMainWindow1InsideLayers_020e2ad8(unsigned int layers, int isEffectEnabled) {
    volatile unsigned short* windowInsideControl = (volatile unsigned short*)0x4000048;
    unsigned int windowInside = (*windowInsideControl & ~0x3f00) | (layers << 8);
    if (isEffectEnabled) windowInside |= 0x2000;
    *windowInsideControl = windowInside;
}
