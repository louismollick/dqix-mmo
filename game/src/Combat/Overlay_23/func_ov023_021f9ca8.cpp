#include <globaldefs.h>

// USA: SetMenuGridLCallback_ov023_021f9ca8
extern "C" ARM void SetMenuGridLCallback_ov023_021f9ca8(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x58) = callbackIndex;
}
