#include <globaldefs.h>

// USA: SetReverseCycle_02088944
extern "C" ARM void SetReverseCycle_02088944(unsigned char* stats) {
    stats[0x66] = 5;
    stats[0x89] = 0;
    ((int*)stats)[5] |= 0x4000000;
}
