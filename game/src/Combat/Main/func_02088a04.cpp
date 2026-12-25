#include <globaldefs.h>

// USA: ClearFeelTheBurn_02088a04
extern "C" ARM void ClearFeelTheBurn_02088a04(void* stats) {
    unsigned char* var0 = (unsigned char*)stats;
    *(int*)(var0 + 0x14) &= ~0x10000000;
    var0[0x63] = 0;
    var0[0x86] = 0;
}
