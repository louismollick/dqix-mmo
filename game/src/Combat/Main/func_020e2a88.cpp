#include <globaldefs.h>

// USA: SetSubWindow1InsideLayers_020e2a88
extern "C" ARM void SetSubWindow1InsideLayers_020e2a88(int layers, int isEffectEnabled) {
    volatile unsigned short* windowInsideControl = (volatile unsigned short*)0x4001048;
    int windowInside = (*windowInsideControl & ~0x3f00) | (layers << 8);
    if (isEffectEnabled) windowInside |= 0x2000;
    *windowInsideControl = windowInside;
}
