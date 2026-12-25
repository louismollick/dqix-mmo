#include <globaldefs.h>

// USA: ReleaseOBJPalette_ov023_021f6e34
extern "C" ARM void ReleaseOBJPalette_ov023_021f6e34(void* objectList, int isSubScreen, unsigned int paletteIndex) {
    if (paletteIndex >= 0x10) return;
    unsigned short* usedPaletteBits = (unsigned short*)((char*)objectList + 0x2c);
    usedPaletteBits[isSubScreen] &= ~(1 << paletteIndex);
}
