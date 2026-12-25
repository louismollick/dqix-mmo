#include <globaldefs.h>

// USA: SetBG2SubControl_ov023_021ec39c
extern "C" ARM void SetBG2SubControl_ov023_021ec39c(int screenSize, int colorMode, int screenBase, int arg3) {
    *(volatile unsigned short*)0x400100c = (unsigned short)((*(volatile unsigned short*)0x400100c & 0x43) |
        (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (arg3 << 2));
}
