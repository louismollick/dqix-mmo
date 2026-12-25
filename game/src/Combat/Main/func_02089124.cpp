#include <globaldefs.h>

// USA: SetRoughNTumble_02089124
extern "C" ARM void SetRoughNTumble_02089124(unsigned char* stats) {
    stats[0x79] = 5;
    stats[0x9c] = 0;
    ((unsigned int*)stats)[6] |= 0x400;
}
