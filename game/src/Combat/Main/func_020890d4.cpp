#include <globaldefs.h>

// USA: SetZeroMPCost_020890d4
extern "C" ARM void SetZeroMPCost_020890d4(unsigned char* stats) {
    stats[0x78] = 5;
    stats[0x9b] = 0;
    ((unsigned int*)stats)[6] |= 0x200;
}
