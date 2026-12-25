#include <globaldefs.h>

// USA: SetTension_02088220
extern "C" ARM void SetTension_02088220(void* stats, int stage) {
    unsigned char* statsBytes = (unsigned char*)stats;
    *(int*)(statsBytes + 0x14) |= 0x800000;
    statsBytes[0x24] = stage;
}
