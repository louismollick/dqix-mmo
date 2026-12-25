#include <globaldefs.h>

// USA: SetRestorativeRainstorm_02088bb4
extern "C" ARM void SetRestorativeRainstorm_02088bb4(unsigned char* stats) {
    stats[0x69] = 6;
    stats[0x8c] = 0;
    ((int*)stats)[5] |= 0x80000000;
}
