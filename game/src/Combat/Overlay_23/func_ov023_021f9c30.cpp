#include <globaldefs.h>

// USA: SetMenuGridXConfirms_ov023_021f9c30
extern "C" ARM void SetMenuGridXConfirms_ov023_021f9c30(void* grid, unsigned char isXConfirm) {
    *(unsigned char*)((char*)grid + 0x62) = isXConfirm;
}
