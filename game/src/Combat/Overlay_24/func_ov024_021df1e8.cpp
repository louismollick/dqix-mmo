#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int CureAilmentsAndDebuffs_ov024_021eae14(void* actionRunner, int targetIndex);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021df1e8 { unsigned char unknown_0_0_ : 7; unsigned char isCriticalHit_0_7_ : 1; };
struct Struct_ov024_021df1e8_2 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; int successCount_14_; };

// USA: ApplyWaveOfReliefEffect_ov024_021df1e8
extern "C" ARM void* ApplyWaveOfReliefEffect_ov024_021df1e8(struct Struct_ov024_021df1e8_2* actionRunner, int actorIndex, int targetIndex) {
	GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
	if (!target) return 0;
	if (CureAilmentsAndDebuffs_ov024_021eae14(actionRunner, targetIndex) > 0) {
		actionRunner->successCount_14_ = actionRunner->successCount_14_ + 1;
	}
	void* result = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
	if (!result) return 0;
	struct Struct_ov024_021df1e8* targetFlags = (struct Struct_ov024_021df1e8*)((char*)actionRunner->pTarget_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, result, target, 0, 0, 0, targetFlags->isCriticalHit_0_7_ != 0);
	return result;
}
