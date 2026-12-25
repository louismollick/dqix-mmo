#include <globaldefs.h>

// USA: SetBG2SubPriority_ov011_0218637c
extern "C" ARM int SetBG2SubPriority_ov011_0218637c(int to) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x400100c;
    int value = (*controlRegister & ~3) | to;
    *controlRegister = value;
    return value;
}
