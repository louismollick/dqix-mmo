#include <globaldefs.h>

// USA: EnableStarflightControl_020ae380
extern "C" ARM void EnableStarflightControl_020ae380(unsigned char* starflight) {
    starflight[0x19c] = 1;
}
