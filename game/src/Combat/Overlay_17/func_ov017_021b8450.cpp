#include <globaldefs.h>

extern "C" void CopyBattleSceneToVRAM_ov000_02160ad0(void*);

// USA: CopyBattleManagerToVRAM_ov017_021b8450
extern "C" ARM void CopyBattleManagerToVRAM_ov017_021b8450(void* battleManager) {
    void* battleScene = *(void**)((char*)battleManager + 0x6ac);
    if (battleScene) CopyBattleSceneToVRAM_ov000_02160ad0(battleScene);
}
