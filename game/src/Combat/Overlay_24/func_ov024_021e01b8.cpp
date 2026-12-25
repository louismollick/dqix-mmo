#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int func_02088ba0(unsigned char* arg0);
extern "C" void SetRestorativeRainstorm_02088bb4(unsigned char* stats);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021e01b8 {
	unsigned int firstMessageId_0_0_ : 10;
	unsigned int secondMessageId_1_2_ : 10;
	unsigned int thirdMessageId_2_4_ : 10;
	unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021e01b8_2 { unsigned char unknown_0_0_ : 7; unsigned char isCriticalHit_0_7_ : 1; };
struct Struct_ov024_021e01b8_3 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; };
struct Struct_ov024_021e01b8_4 { char unknown_0_[0x20]; struct Struct_ov024_021e01b8 messageIds_20_; struct Struct_ov024_021e01b8 resultMessageIds_24_; };

// USA: ApplyRestorativeRainstormEffect_ov024_021e01b8
extern "C" ARM void* ApplyRestorativeRainstormEffect_ov024_021e01b8(struct Struct_ov024_021e01b8_3* actionRunner, int actorIndex, int targetIndex, struct Struct_ov024_021e01b8_4* action, int amount, int arg5, unsigned char isHit) {
	GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
	if (!target) return 0;
	int isTargetAlive = func_02088ba0((unsigned char*)target->currentStats_);
	unsigned short messageId;
	if (isTargetAlive != 0 && isHit != 0) {
		SetRestorativeRainstorm_02088bb4((unsigned char*)target->currentStats_);
		messageId = SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, action->messageIds_20_.thirdMessageId_2_4_, action->resultMessageIds_24_.firstMessageId_0_0_);
	} else {
		messageId = SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, action->resultMessageIds_24_.secondMessageId_1_2_, action->resultMessageIds_24_.thirdMessageId_2_4_);
	}
	void* result = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
	if (!result) return 0;
	AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, messageId);
	struct Struct_ov024_021e01b8_2* targetFlags = (struct Struct_ov024_021e01b8_2*)((char*)actionRunner->pTarget_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, result, target, 0, 0, 0, targetFlags->isCriticalHit_0_7_ != 0);
	return result;
}
