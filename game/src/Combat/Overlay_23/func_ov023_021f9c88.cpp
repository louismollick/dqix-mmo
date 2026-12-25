#include <globaldefs.h>

// USA: SetMenuGridYCallback_ov023_021f9c88
extern "C" ARM void SetMenuGridYCallback_ov023_021f9c88(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x50) = callbackIndex;
}
