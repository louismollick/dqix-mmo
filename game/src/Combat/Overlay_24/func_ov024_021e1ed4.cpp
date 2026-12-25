#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_02087860;
struct Struct_02087e18;
struct Struct_02087e6c;
extern "C" int CanChangeDefenseBuff_02087860(Struct_02087860* stats, unsigned char isLowering);
extern "C" int ChangeDefenseBuff_020878b4(void* stats, int stages);
extern "C" int func_02087e18(Struct_02087e18* arg0, unsigned char arg1);
extern "C" int ChangeBreathResistanceBuff_02087e6c(Struct_02087e6c* stats, int stages);
extern "C" int CanChangeAttackBuff_0208776c(void* stats, int isLowering);
extern "C" int ChangeAttackBuff_020877c0(void* stats, int stages);
void UpdateCombatantDefense(int random, int combatantId);
void UpdateCombatantAttack(int random, int combatantId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021e1ed4_3 {
	char unknown_0_[0x24];
	unsigned int unknown_24_0_ : 10;
	unsigned int secondMessageId_25_2_ : 10;
	unsigned int unknown_26_4_ : 10;
	unsigned int unknown_27_6_ : 2;
};

struct Struct_ov024_021e1ed4 { unsigned char unknown_0_0_ : 7; unsigned char isCriticalHit_0_7_ : 1; };
struct Struct_ov024_021e1ed4_2 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; };

extern "C" int func_ov024_021e95d4(struct Struct_ov024_021e1ed4_2* arg0, int arg1, struct Struct_ov024_021e1ed4_3* arg2, int arg3, signed char arg4, unsigned char arg5, unsigned char arg6);
extern "C" int func_ov024_021e94c4(struct Struct_ov024_021e1ed4_2* arg0, int arg1, struct Struct_ov024_021e1ed4_3* arg2, int arg3, signed char arg4, unsigned char arg5, unsigned char arg6);

// USA: ApplyBrownieBoostEffect_ov024_021e1ed4
extern "C" ARM void* ApplyBrownieBoostEffect_ov024_021e1ed4(struct Struct_ov024_021e1ed4_2* actionRunner, int actorIndex, int targetIndex, struct Struct_ov024_021e1ed4_3* action) {
	GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
	if (!target) return 0;
	void* result = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
	if (!result) return 0;
	int isAnyBuffChanged = 0;
	if (CanChangeDefenseBuff_02087860((Struct_02087860*)target->currentStats_, 0)) {
		isAnyBuffChanged = 1;
		int defenseBuff = ChangeDefenseBuff_020878b4(target->currentStats_, 1);
		UpdateCombatantDefense((int)actionRunner->pBattle_10_, targetIndex);
		AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, func_ov024_021e95d4(actionRunner, targetIndex, action, 0, defenseBuff, 1, 1));
	}
	if (func_02087e18((Struct_02087e18*)target->currentStats_, 0)) {
		isAnyBuffChanged = 1;
		int breathResistanceBuff = ChangeBreathResistanceBuff_02087e6c((Struct_02087e6c*)target->currentStats_, 1);
		int breathMessageId;
		switch (breathResistanceBuff) {
			case 2: breathMessageId = 0x1b0; break;
			case 0: breathMessageId = 0x1af; break;
			default: breathMessageId = 0x1b1; break;
		}
		AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, breathMessageId);
	}
	if (CanChangeAttackBuff_0208776c(target->currentStats_, 0)) {
		isAnyBuffChanged = 1;
		int attackBuff = ChangeAttackBuff_020877c0(target->currentStats_, 1);
		UpdateCombatantAttack((int)actionRunner->pBattle_10_, targetIndex);
		AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, func_ov024_021e94c4(actionRunner, targetIndex, action, 0, attackBuff, 1, 1));
	}
	if (!isAnyBuffChanged) {
		AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, (unsigned short)action->secondMessageId_25_2_);
	}
	struct Struct_ov024_021e1ed4* targetFlags = (struct Struct_ov024_021e1ed4*)((char*)actionRunner->pTarget_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, result, target, 0, 0, 0, targetFlags->isCriticalHit_0_7_ != 0);
	return result;
}
