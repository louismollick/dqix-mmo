#include <globaldefs.h>

// USA: SetBG1Priority_ov017_02199998
extern "C" ARM int SetBG1Priority_ov017_02199998(int to) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x400000a;
    int value = (*controlRegister & ~3) | to;
    *controlRegister = value;
    return value;
}
