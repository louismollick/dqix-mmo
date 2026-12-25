#include <globaldefs.h>

// USA: IsBattleSceneRunning_ov017_021b8b54
extern "C" ARM int IsBattleSceneRunning_ov017_021b8b54(void* battleManager) {
    unsigned short state = *(unsigned short*)((char*)battleManager + 0x600 + 0xb4);
    return state == 0 ? 1 : 0;
}
