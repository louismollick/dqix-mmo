#include <globaldefs.h>

// USA: SetBG0SubPriority_ov011_021863b4
extern "C" ARM int SetBG0SubPriority_ov011_021863b4(int to) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x4001008;
    int value = (*controlRegister & ~3) | to;
    *controlRegister = value;
    return value;
}
