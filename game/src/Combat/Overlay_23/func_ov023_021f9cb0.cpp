#include <globaldefs.h>

// USA: SetMenuGridRCallback_ov023_021f9cb0
extern "C" ARM void SetMenuGridRCallback_ov023_021f9cb0(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x5a) = callbackIndex;
}
