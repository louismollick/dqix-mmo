#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int func_02088980(unsigned char* arg0);
extern "C" void SetVanish_02088994(unsigned char* stats);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
struct Struct_ov024_021e093c { int lowBits_0_; int highBits_4_; };
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, struct Struct_ov024_021e093c flags, int isCriticalHit);

struct Struct_ov024_021e093c_2 {
	unsigned int firstMessageId_0_0_ : 10;
	unsigned int secondMessageId_1_2_ : 10;
	unsigned int thirdMessageId_2_4_ : 10;
	unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021e093c_3 { unsigned char unknown_0_0_ : 7; unsigned char isCriticalHit_0_7_ : 1; };
struct Struct_ov024_021e093c_4 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; };
struct Struct_ov024_021e093c_5 { char unknown_0_[0x20]; struct Struct_ov024_021e093c_2 messageIds_20_; struct Struct_ov024_021e093c_2 resultMessageIds_24_; };

// USA: ApplyVanishEffect_ov024_021e093c
extern "C" ARM void* ApplyVanishEffect_ov024_021e093c(struct Struct_ov024_021e093c_4* actionRunner, int actorIndex, int targetIndex, struct Struct_ov024_021e093c_5* action, int amount, int arg5, unsigned char isHit) {
	GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
	if (!target) return 0;
	struct Struct_ov024_021e093c resultFlags;
	resultFlags.lowBits_0_ = 0;
	resultFlags.highBits_4_ = 0;
	int isTargetAlive = func_02088980((unsigned char*)target->currentStats_);
	unsigned short messageId;
	if (isTargetAlive != 0 && isHit != 0) {
		SetVanish_02088994((unsigned char*)target->currentStats_);
		SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x2c);
		messageId = SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, action->messageIds_20_.thirdMessageId_2_4_, action->resultMessageIds_24_.firstMessageId_0_0_);
	} else {
		messageId = SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, action->resultMessageIds_24_.secondMessageId_1_2_, action->resultMessageIds_24_.thirdMessageId_2_4_);
	}
	void* result = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
	if (!result) return 0;
	AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, messageId);
	struct Struct_ov024_021e093c_3* targetFlags = (struct Struct_ov024_021e093c_3*)((char*)actionRunner->pTarget_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, result, target, 0, resultFlags, targetFlags->isCriticalHit_0_7_ != 0);
	return result;
}
