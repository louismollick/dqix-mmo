#include <globaldefs.h>

// USA: SetBG1SubControl_ov023_021ec368
extern "C" ARM void SetBG1SubControl_ov023_021ec368(int screenSize, int colorMode, int screenBase, int arg3, int extPaletteSlot) {
    unsigned short* controlRegister = (unsigned short*)0x400100a;
    *controlRegister = (*controlRegister & 0x43) | (screenSize << 0xe) | (colorMode << 0x7) | (screenBase << 0x8) | (arg3 << 0x2) | (extPaletteSlot << 0xd);
}
