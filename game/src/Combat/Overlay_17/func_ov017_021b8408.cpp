#include <globaldefs.h>

struct BattleManager_ov017_021a3ddc { unsigned char unknown_0_[0x6ac]; void* pBattleScene_6ac_; };

extern "C" void DrawBattleScene3D_ov000_02160b54(void*);

// USA: DrawBattleManager3D_ov017_021b8408
extern "C" ARM void DrawBattleManager3D_ov017_021b8408(BattleManager_ov017_021a3ddc* battleManager) {
	void* battleScene = battleManager->pBattleScene_6ac_;
	if (battleScene) DrawBattleScene3D_ov000_02160b54(battleScene);
}
