#include <globaldefs.h>

// USA: SetBG0SubControl_ov011_021861b0
extern "C" ARM void SetBG0SubControl_ov011_021861b0(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot) {
    unsigned short* controlRegister = (unsigned short*)0x4001008;
    *controlRegister = (*controlRegister & 0x43) | (screenSize << 0xe) | (colorMode << 0x7) | (screenBase << 0x8) | (characterBase << 0x2) | (extPaletteSlot << 0xd);
}
