#include <globaldefs.h>

// USA: SetBG2Priority_ov017_021999e0
extern "C" ARM int SetBG2Priority_ov017_021999e0(int to) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x400000c;
    int value = (*controlRegister & ~3) | to;
    *controlRegister = value;
    return value;
}
