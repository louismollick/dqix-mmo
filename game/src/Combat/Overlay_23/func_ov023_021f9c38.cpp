#include <globaldefs.h>

// USA: SetMenuGridXScriptEntry_ov023_021f9c38
extern "C" ARM void SetMenuGridXScriptEntry_ov023_021f9c38(void* grid, unsigned short entryId) {
    *(unsigned short*)((char*)grid + 0x3c) = entryId;
}
