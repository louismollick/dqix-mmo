#include <globaldefs.h>

// USA: GetFreeMemoryEnd_020c8520
extern "C" ARM int GetFreeMemoryEnd_020c8520(int regionIndex) {
    return ((volatile int*)0x27ffdc4)[regionIndex];
}
