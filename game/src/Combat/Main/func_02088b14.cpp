#include <globaldefs.h>

// USA: SetAlmaMater_02088b14
extern "C" ARM void SetAlmaMater_02088b14(unsigned char* stats) {
    stats[0x67] = 6;
    stats[0x8a] = 0;
    ((int*)stats)[5] |= 0x400000;
}
