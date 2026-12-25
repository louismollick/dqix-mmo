#include <globaldefs.h>

// USA: SetMenuGridDownCallback_ov023_021f9c80
extern "C" ARM void SetMenuGridDownCallback_ov023_021f9c80(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x4e) = callbackIndex;
}
