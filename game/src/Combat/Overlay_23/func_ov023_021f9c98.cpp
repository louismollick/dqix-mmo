#include <globaldefs.h>

// USA: SetMenuGridRightCallback_ov023_021f9c98
extern "C" ARM void SetMenuGridRightCallback_ov023_021f9c98(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x54) = callbackIndex;
}
