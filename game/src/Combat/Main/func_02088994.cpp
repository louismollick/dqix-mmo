#include <globaldefs.h>

// USA: SetVanish_02088994
extern "C" ARM void SetVanish_02088994(unsigned char* stats) {
    stats[0x62] = 5;
    stats[0x85] = 0;
    ((int*)stats)[5] |= 0x8000000;
}
