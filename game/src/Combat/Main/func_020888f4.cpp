#include <globaldefs.h>

// USA: SetReflect_020888f4
extern "C" ARM void SetReflect_020888f4(unsigned char* stats) {
    stats[0x61] = 5;
    stats[0x84] = 0;
    ((int*)stats)[5] |= 0x200;
}
