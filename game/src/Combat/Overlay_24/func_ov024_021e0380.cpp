#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_02087a48;
struct Struct_02087a9c;
extern "C" int func_02087a48(struct Struct_02087a48* arg0, int arg1);
extern "C" int ChangeCharmBuff_02087a9c(struct Struct_02087a9c* stats, int stages);
void UpdateCombatantCharm(int unused, int combatantId);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void ClearMessageOfAvoidedEffect_ov024_021e8bf0(void* actionRunner, void* target, unsigned short* messageId);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021e0380_2 {
    unsigned int unknown_0_0_ : 10;
    unsigned int secondMessageId_1_2_ : 10;
    unsigned int thirdMessageId_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};
struct Struct_ov024_021e0380_3 { unsigned char unknown_0_0_ : 7; unsigned char isCriticalHit_0_7_ : 1; };
struct Struct_ov024_021e0380_4 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; };
struct Struct_ov024_021e0380 { char unknown_0_[0x24]; struct Struct_ov024_021e0380_2 resultMessageIds_24_; char unknown_28_[0x8]; short stages_30_; };

// USA: ApplyCharmBuffEffect_ov024_021e0380
extern "C" ARM void* ApplyCharmBuffEffect_ov024_021e0380(struct Struct_ov024_021e0380_4* actionRunner, int actorIndex, int targetIndex, struct Struct_ov024_021e0380* action, int amount, int arg5, unsigned char isHit) {
	GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
	if (!target) return 0;
	int isApplied = 0;
	int stage = 0;
	if (isHit != 0) {
		int stages = action->stages_30_;
		if (stages < -2) stages = -2;
		if (stages > 2) stages = 2;
		int isLowering = 0;
		if (stages < 0) isLowering = 1;
		if (func_02087a48((struct Struct_02087a48*)target->currentStats_, (unsigned char)isLowering)) {
			stage = ChangeCharmBuff_02087a9c((struct Struct_02087a9c*)target->currentStats_, (signed char)stages);
			UpdateCombatantCharm((int)actionRunner->pBattle_10_, targetIndex);
			isApplied = 1;
		}
	}
	unsigned short messageId = 0;
	if (isApplied) {
		if (action->stages_30_ > 0 && stage == 2) messageId = 0xf7;
	} else {
		messageId = SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, action->resultMessageIds_24_.secondMessageId_1_2_, action->resultMessageIds_24_.thirdMessageId_2_4_);
	}
	void* result = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
	if (!result) return 0;
	ClearMessageOfAvoidedEffect_ov024_021e8bf0(actionRunner, actionRunner->pTarget_c_, &messageId);
	AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, messageId);
	struct Struct_ov024_021e0380_3* targetFlags = (struct Struct_ov024_021e0380_3*)((char*)actionRunner->pTarget_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, result, target, 0, 0, 0, targetFlags->isCriticalHit_0_7_ != 0);
	return result;
}
