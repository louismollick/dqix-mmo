#include <globaldefs.h>

// USA: ClearFocusPocus_02088b84
extern "C" ARM void ClearFocusPocus_02088b84(unsigned char* stats) {
    ((int*)stats)[5] &= ~0x40000000;
    stats[0x68] = 0;
    stats[0x8b] = 0;
}
