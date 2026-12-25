#include <globaldefs.h>

// USA: SetMenuGridLeftCallback_ov023_021f9ca0
extern "C" ARM void SetMenuGridLeftCallback_ov023_021f9ca0(void* grid, unsigned short callbackIndex) {
    *(unsigned short*)((char*)grid + 0x56) = callbackIndex;
}
