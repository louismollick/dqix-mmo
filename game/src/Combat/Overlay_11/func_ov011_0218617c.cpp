#include <globaldefs.h>

// USA: SetBG1SubControl_ov011_0218617c
extern "C" ARM void SetBG1SubControl_ov011_0218617c(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot) {
    unsigned short* controlRegister = (unsigned short*)0x400100a;
    *controlRegister = (*controlRegister & 0x43) | (screenSize << 0xe) | (colorMode << 0x7) | (screenBase << 0x8) | (characterBase << 0x2) | (extPaletteSlot << 0xd);
}
