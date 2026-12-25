#include <globaldefs.h>

// USA: SetMenuGridXCallback_ov023_021f9c90
extern "C" ARM void SetMenuGridXCallback_ov023_021f9c90(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x52) = callbackIndex;
}
