#include <globaldefs.h>

// USA: SetFocusPocus_02088b64
extern "C" ARM void SetFocusPocus_02088b64(unsigned char* stats) {
    stats[0x68] = 6;
    stats[0x8b] = 0;
    ((int*)stats)[5] |= 0x40000000;
}
