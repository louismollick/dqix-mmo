#include <globaldefs.h>

// USA: SetBG3SubControl_ov011_02186124
extern "C" ARM void SetBG3SubControl_ov011_02186124(int screenSize, int colorMode, int screenBase, int characterBase) {
    unsigned short* controlRegister = (unsigned short*)0x400100e;
    *controlRegister = (*controlRegister & 0x43) | (screenSize << 0xe) | (colorMode << 0x7) | (screenBase << 0x8) | (characterBase << 0x2);
}
