#include <globaldefs.h>

// USA: SetBG2Control_ov011_02186210
extern "C" ARM void SetBG2Control_ov011_02186210(int screenSize, int colorMode, int screenBase, int characterBase) {
    unsigned short* controlRegister = (unsigned short*)0x400000c;
    *controlRegister = (*controlRegister & 0x43) | (screenSize << 0xe) | (colorMode << 0x7) | (screenBase << 0x8) | (characterBase << 0x2);
}
