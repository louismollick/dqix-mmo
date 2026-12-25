#include <globaldefs.h>

// USA: SetBG2Priority_ov011_021863ec
extern "C" ARM int SetBG2Priority_ov011_021863ec(int to) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x400000c;
    int value = (*controlRegister & ~3) | to;
    *controlRegister = value;
    return value;
}
