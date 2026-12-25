#include <globaldefs.h>

// USA: GetFreeMemoryStart_020c8534
extern "C" ARM int GetFreeMemoryStart_020c8534(int regionIndex) {
    return ((volatile int*)0x27ffda0)[regionIndex];
}
