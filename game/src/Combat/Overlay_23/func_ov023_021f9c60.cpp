#include <globaldefs.h>

// USA: SetMenuGridCancelCallback_ov023_021f9c60
extern "C" ARM void SetMenuGridCancelCallback_ov023_021f9c60(void* grid, unsigned short callbackIndex) {
    *(short*)((char*)grid + 0x46) = callbackIndex;
}
