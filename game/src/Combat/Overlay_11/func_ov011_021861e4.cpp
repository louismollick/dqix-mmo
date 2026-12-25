#include <globaldefs.h>

// USA: SetBG3Control_ov011_021861e4
extern "C" ARM void SetBG3Control_ov011_021861e4(int screenSize, int colorMode, int screenBase, int characterBase) {
    unsigned short* controlRegister = (unsigned short*)0x400000e;
    *controlRegister = (*controlRegister & 0x43) | (screenSize << 0xe) | (colorMode << 0x7) | (screenBase << 0x8) | (characterBase << 0x2);
}
