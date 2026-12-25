#include <globaldefs.h>

// USA: ClearSchizofanic_02088aa8
extern "C" ARM void ClearSchizofanic_02088aa8(unsigned char* stats) {
    *(int*)(stats + 0x14) &= ~0x100000;
}
