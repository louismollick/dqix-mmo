#include <globaldefs.h>

extern "C" void DrawBattleScene2D_ov000_02160c84(void*);

// USA: DrawBattleManager2D_ov017_021b8438
extern "C" ARM void DrawBattleManager2D_ov017_021b8438(void* battleManager) {
    void* battleScene = *(void**)((char*)battleManager + 0x6ac);
    if (battleScene) DrawBattleScene2D_ov000_02160c84(battleScene);
}
