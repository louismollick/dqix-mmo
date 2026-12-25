#include <globaldefs.h>

// USA: ClearInactive_020884f8
extern "C" ARM void ClearInactive_020884f8(unsigned char* stats) {
    *(int*)(stats + 0x14) &= ~0x80000;
    *(unsigned short*)(stats + 0x22) &= ~0x3c;
}
