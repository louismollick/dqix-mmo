#include <globaldefs.h>

// USA: ReserveOBJPalette_ov023_021f6e10
extern "C" ARM void ReserveOBJPalette_ov023_021f6e10(void* objectList, int isSubScreen, unsigned int paletteIndex) {
    if (paletteIndex >= 0x10) return;
    unsigned short* usedPaletteBits = (unsigned short*)((char*)objectList + 0x2c);
    usedPaletteBits[isSubScreen] |= (1 << paletteIndex);
}
