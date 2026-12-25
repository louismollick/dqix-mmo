#include <globaldefs.h>

// USA: SetBG1SubPriority_ov011_02186398
extern "C" ARM int SetBG1SubPriority_ov011_02186398(int to) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x400100a;
    int value = (*controlRegister & ~3) | to;
    *controlRegister = value;
    return value;
}
