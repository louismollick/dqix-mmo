#include <globaldefs.h>
#include "GameState/GameState.h"

GameObject* GetCombatantByID(int unused, int id);
extern "C" int CureAilmentsAndDebuffs_ov024_021eae14(void* actionRunner, int targetIndex);
struct ActionRunner_ov024_021e2bd0;
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(struct ActionRunner_ov024_021e2bd0* actionRunner, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021e40d8 { char unknown_0_[0x10]; void* pBattle_10_; };

// USA: func_ov024_021e40d8
extern "C" ARM long long func_ov024_021e40d8(struct Struct_ov024_021e40d8* arg0, int arg1, int arg2) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	if (CureAilmentsAndDebuffs_ov024_021eae14(arg0, arg2) > 0) {
		void* var1 = AddExtraTargetResult_ov024_021e8ca0((struct ActionRunner_ov024_021e2bd0*)arg0, 0xcb);
		if (var1) {
			SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var1, var0, 0, 0, 0, 0);
		}
	}
	return 0;
}
