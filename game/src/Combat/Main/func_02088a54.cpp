#include <globaldefs.h>

// USA: ClearRotstopper_02088a54
extern "C" ARM void ClearRotstopper_02088a54(unsigned char* stats) {
    *(int*)(stats + 0x14) &= ~0x20000000;
    stats[0x64] = 0;
    stats[0x87] = 0;
}
