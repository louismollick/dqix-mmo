#include <globaldefs.h>

// USA: ClearVanish_020889b4
extern "C" ARM void ClearVanish_020889b4(void* stats) {
    unsigned char* var0 = (unsigned char*)stats;
    *(int*)(var0 + 0x14) &= ~0x8000000;
    var0[0x62] = 0;
    var0[0x85] = 0;
}
