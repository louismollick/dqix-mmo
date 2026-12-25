#include <globaldefs.h>

// USA: SetMainWindowOutsideLayers_020e2b50
extern "C" ARM void SetMainWindowOutsideLayers_020e2b50(unsigned int layers, int isEffectEnabled) {
    volatile unsigned short* windowOutsideControl = (volatile unsigned short*)0x400004a;
    unsigned int windowOutside = (*windowOutsideControl & ~0x3f) | layers;
    if (isEffectEnabled) windowOutside |= 0x20;
    *windowOutsideControl = windowOutside;
}
