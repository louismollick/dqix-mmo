#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" void RemoveMagicalEffects_ov024_021ea85c(void* actionRunner, int targetIndex, int addRemovedMessage);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
struct ActionRunner_ov024_021e2bd0;
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(struct ActionRunner_ov024_021e2bd0* actionRunner, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, unsigned long long flags, int isCriticalHit);

struct Struct_ov024_021e3cec { char unknown_0_[0x10]; void* pBattle_10_; };

// USA: func_ov024_021e3cec
extern "C" ARM unsigned long long func_ov024_021e3cec(struct Struct_ov024_021e3cec* arg0, int arg1, int arg2) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	RemoveMagicalEffects_ov024_021ea85c(arg0, arg2, 1);
	union { struct { int unknown_0_; int unknown_4_; }; unsigned long long unknown1_0_; } var1;
	var1.unknown_0_ = 0;
	var1.unknown_4_ = 0;
	SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_, &var1, 0x28);
	void* var2 = AddExtraTargetResult_ov024_021e8ca0((struct ActionRunner_ov024_021e2bd0*)arg0, 0);
	if (var2) {
		SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var2, var0, 0, var1.unknown1_0_, 0);
	}
	return 0;
}
