#include <globaldefs.h>

// USA: SetRotstopper_02088a34
extern "C" ARM void SetRotstopper_02088a34(unsigned char* stats) {
    stats[0x64] = 4;
    stats[0x87] = 0;
    *(int*)(stats + 0x14) |= 0x20000000;
}
