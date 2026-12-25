#include <globaldefs.h>

// USA: SetTwocusPocus_02088d7c
extern "C" ARM void SetTwocusPocus_02088d7c(unsigned char* stats) {
    stats[0x7d] = 5;
    stats[0xa0] = 0;
    *(int*)(stats + 0x18) |= 0x100;
}
