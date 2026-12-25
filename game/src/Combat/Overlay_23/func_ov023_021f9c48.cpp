#include <globaldefs.h>

// USA: SetMenuGridConfirmCallback_ov023_021f9c48
extern "C" ARM void SetMenuGridConfirmCallback_ov023_021f9c48(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x40) = callbackIndex;
}
