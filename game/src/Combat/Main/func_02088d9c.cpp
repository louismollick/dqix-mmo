#include <globaldefs.h>

// USA: ClearTwocusPocus_02088d9c
extern "C" ARM void ClearTwocusPocus_02088d9c(unsigned char* stats) {
    *(int*)(stats + 0x18) &= ~0x100;
    stats[0x7d] = 0;
    stats[0xa0] = 0;
}
