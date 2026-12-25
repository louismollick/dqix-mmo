#include <globaldefs.h>

// USA: SetBG2Control_ov017_021999b4
extern "C" ARM int SetBG2Control_ov017_021999b4(int screenSize, int colorMode, int screenBase, int characterBase) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x400000c;
    int newValue = (*controlRegister & 0x43) | (screenSize << 14);
    newValue |= (colorMode << 7);
    newValue |= (screenBase << 8);
    newValue |= (characterBase << 2);
    *controlRegister = newValue;
    return newValue;
}
