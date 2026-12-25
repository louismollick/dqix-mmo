#include <globaldefs.h>

// USA: SetBG0Priority_ov011_02186424
extern "C" ARM int SetBG0Priority_ov011_02186424(int to) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x4000008;
    int value = (*controlRegister & ~3) | to;
    *controlRegister = value;
    return value;
}
