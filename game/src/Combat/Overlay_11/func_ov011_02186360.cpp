#include <globaldefs.h>

// USA: SetBG3SubPriority_ov011_02186360
extern "C" ARM int SetBG3SubPriority_ov011_02186360(int to) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x400100e;
    int value = (*controlRegister & ~3) | to;
    *controlRegister = value;
    return value;
}
