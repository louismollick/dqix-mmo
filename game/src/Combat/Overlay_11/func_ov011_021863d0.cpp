#include <globaldefs.h>

// USA: SetBG3Priority_ov011_021863d0
extern "C" ARM int SetBG3Priority_ov011_021863d0(int to) {
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x400000e;
    int value = (*controlRegister & ~3) | to;
    *controlRegister = value;
    return value;
}
