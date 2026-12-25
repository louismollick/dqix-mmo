#include <globaldefs.h>

enum { Enum_ov000_02160fbc_22004 = 0x55f4 };

// USA: ClearBattleSceneFlags_ov000_02160fbc
extern "C" ARM void ClearBattleSceneFlags_ov000_02160fbc(void* battleScene, int flags) {
    *(int*)((char*)battleScene + Enum_ov000_02160fbc_22004) &= ~flags;
}
