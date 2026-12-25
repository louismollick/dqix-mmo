#include <globaldefs.h>

// USA: SetMenuGridSelectCallback_ov023_021f9c70
extern "C" ARM void SetMenuGridSelectCallback_ov023_021f9c70(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x4a) = callbackIndex;
}
