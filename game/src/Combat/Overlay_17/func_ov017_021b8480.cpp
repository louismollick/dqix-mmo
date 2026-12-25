#include <globaldefs.h>

// USA: GetBattleManagerState_ov017_021b8480
extern "C" ARM unsigned short GetBattleManagerState_ov017_021b8480(void* battleManager) {
    return *(unsigned short*)((char*)battleManager + 0x6b4);
}
