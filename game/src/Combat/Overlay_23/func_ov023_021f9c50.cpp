#include <globaldefs.h>

// USA: SetMenuGridConfirmScriptEntry_ov023_021f9c50
extern "C" ARM void SetMenuGridConfirmScriptEntry_ov023_021f9c50(void* grid, unsigned short entryId) {
    *(unsigned short*)((char*)grid + 0x42) = entryId;
}
