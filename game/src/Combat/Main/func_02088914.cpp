#include <globaldefs.h>

// USA: ClearReflect_02088914
extern "C" ARM void ClearReflect_02088914(unsigned char* stats) {
    *(int*)(stats + 0x14) &= ~0x200;
    stats[0x61] = 0;
    stats[0x84] = 0;
}
