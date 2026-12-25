#include <globaldefs.h>

// USA: DisableStarflightControl_020ae38c
extern "C" ARM void DisableStarflightControl_020ae38c(unsigned char* starflight) {
    starflight[0x19c] = 0;
}
