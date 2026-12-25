#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int func_020890c0(unsigned char* arg0);
extern "C" void SetZeroMPCost_020890d4(unsigned char* stats);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021e1580 {
    unsigned int firstMessageId_0_0_ : 10;
    unsigned int secondMessageId_1_2_ : 10;
    unsigned int thirdMessageId_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};
struct Struct_ov024_021e1580_2 { unsigned char unknown_0_0_ : 7; unsigned char isCriticalHit_0_7_ : 1; };
struct Struct_ov024_021e1580_3 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; char unknown_14_[0x6e - 0x14]; unsigned char hasActionMessage_6e_; };
struct Struct_ov024_021e1580_4 { unsigned int id_0_0_ : 12; unsigned int unknown_1_4_ : 20; };
struct Struct_ov024_021e1580_5 {
    char unknown_0_[4];
    struct Struct_ov024_021e1580_4 idWord_4_;
    char unknown_8_[0x20 - 8];
    struct Struct_ov024_021e1580 messageIds_20_;
    struct Struct_ov024_021e1580 resultMessageIds_24_;
};

// USA: ApplyZeroMPCostEffect_ov024_021e1580
extern "C" ARM void* ApplyZeroMPCostEffect_ov024_021e1580(struct Struct_ov024_021e1580_3* actionRunner, int actorIndex, int targetIndex, struct Struct_ov024_021e1580_5* action, int amount, int arg5, unsigned char isHit) {
	GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
	if (!target) return 0;
	int isTargetAlive = func_020890c0((unsigned char*)target->currentStats_);
	unsigned short messageId;
	if (isTargetAlive != 0 && isHit != 0) {
		SetZeroMPCost_020890d4((unsigned char*)target->currentStats_);
		messageId = SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, action->messageIds_20_.thirdMessageId_2_4_, action->resultMessageIds_24_.firstMessageId_0_0_);
	} else {
		messageId = SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, action->resultMessageIds_24_.secondMessageId_1_2_, action->resultMessageIds_24_.thirdMessageId_2_4_);
	}
	void* result = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
	if (!result) return 0;
	int actionId = action->idWord_4_.id_0_0_;
	if (actionId == 0x1fb || actionRunner->hasActionMessage_6e_ == 0) {
		AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, messageId);
		actionRunner->hasActionMessage_6e_ = 1;
	}
	struct Struct_ov024_021e1580_2* targetFlags = (struct Struct_ov024_021e1580_2*)((char*)actionRunner->pTarget_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, result, target, 0, 0, 0, targetFlags->isCriticalHit_0_7_ != 0);
	return result;
}
