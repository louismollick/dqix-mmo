#include <globaldefs.h>

// USA: SetSchizofanic_02088a94
extern "C" ARM void SetSchizofanic_02088a94(unsigned char* stats) {
    *(int*)(stats + 0x14) = (*(int*)(stats + 0x14) | 0x100000) & ~0x200000;
}
