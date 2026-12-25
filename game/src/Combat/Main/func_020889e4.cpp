#include <globaldefs.h>

// USA: SetFeelTheBurn_020889e4
extern "C" ARM void SetFeelTheBurn_020889e4(unsigned char* stats) {
    stats[0x63] = 4;
    stats[0x86] = 0;
    ((int*)stats)[5] |= 0x10000000;
}
