#include <globaldefs.h>

// USA: ClearReverseCycle_02088964
extern "C" ARM void ClearReverseCycle_02088964(unsigned char* stats) {
    *(int*)(stats + 0x14) &= ~0x4000000;
    stats[0x66] = 0;
    stats[0x89] = 0;
}
