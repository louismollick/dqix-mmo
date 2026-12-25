#include <globaldefs.h>

// USA: SetMenuGridYScriptEntry_ov023_021f9c40
extern "C" ARM void SetMenuGridYScriptEntry_ov023_021f9c40(void* grid, unsigned short entryId) {
    *(unsigned short*)((char*)grid + 0x3e) = entryId;
}
