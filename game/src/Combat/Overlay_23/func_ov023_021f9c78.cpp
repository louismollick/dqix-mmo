#include <globaldefs.h>

// USA: SetMenuGridUpCallback_ov023_021f9c78
extern "C" ARM void SetMenuGridUpCallback_ov023_021f9c78(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x4c) = callbackIndex;
}
