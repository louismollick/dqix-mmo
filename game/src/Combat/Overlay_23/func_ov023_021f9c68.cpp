#include <globaldefs.h>

// USA: SetMenuGridPageChangeCallback_ov023_021f9c68
extern "C" ARM void SetMenuGridPageChangeCallback_ov023_021f9c68(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x48) = callbackIndex;
}
