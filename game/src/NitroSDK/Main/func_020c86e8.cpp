#include <globaldefs.h>

// USA: SetFreeMemoryStart_020c86e8
extern "C" ARM void SetFreeMemoryStart_020c86e8(int regionIndex, int freeStart) {
    ((volatile int*)0x27ffda0)[regionIndex] = freeStart;
}
