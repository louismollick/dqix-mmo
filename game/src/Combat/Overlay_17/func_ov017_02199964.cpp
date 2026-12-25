#include <globaldefs.h>

// USA: SetBG1Control_ov017_02199964
extern "C" ARM void SetBG1Control_ov017_02199964(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x400000a;
    unsigned short newValue = (*controlRegister & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (characterBase << 2) | (extPaletteSlot << 13);
    *controlRegister = newValue;
}
