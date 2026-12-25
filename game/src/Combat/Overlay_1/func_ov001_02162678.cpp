#include <globaldefs.h>

// USA: SetBG3Control_ov001_02162678
extern "C" ARM void SetBG3Control_ov001_02162678(int screenSize, int colorMode, int screenBase, int characterBase) {
    unsigned short *controlRegister = (unsigned short*)0x400000e;
    *controlRegister = (unsigned short)((*controlRegister & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (characterBase << 2));
}
