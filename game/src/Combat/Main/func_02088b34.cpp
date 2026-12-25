#include <globaldefs.h>

// USA: ClearAlmaMater_02088b34
extern "C" ARM void ClearAlmaMater_02088b34(unsigned char* stats) {
    ((int*)stats)[5] &= ~0x400000;
    stats[0x67] = 0;
    stats[0x8a] = 0;
}
