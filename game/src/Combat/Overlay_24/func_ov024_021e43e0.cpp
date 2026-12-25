#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"
#include "Util/Random.h"

struct Struct_ov024_021e43e0 { char unknown_0_[0x10]; void* pBattle_10_; };
struct Struct_ov024_021e43e0_2 {
	char unknown_0_[0x14];
	unsigned int enemyHitChance_14_0_ : 7;
	unsigned int minHitChance_14_7_ : 7;
	unsigned int unknown_15_6_ : 18;
	char unknown_18_[0x32 - 0x18];
	short dazzleType_32_;
};
struct Struct_ov024_021e43e0_3 {
	char unknown_0_[0x14];
	int statusFlags_14_;
	char unknown_18_[0x22 - 0x18];
	unsigned short unknown_22_0_ : 6;
	unsigned short dazzleType_22_6_ : 3;
	unsigned short unknown_23_1_ : 7;
	char unknown_24_[0x46 - 0x24];
	unsigned char dazzleSusceptibility_46_;
};

extern "C" int func_02088840(unsigned char* arg0);
extern "C" int func_ov024_021e9198(struct Struct_ov024_021e43e0* arg0, int arg1, short arg2, int arg3);
extern "C" int CanPlayStatusDamageAnimation_ov024_021eb4b0(int actionRunner, int statusFlags, int statusBit);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
extern "C" void SetDazzle_02088854(unsigned char* arg0);
struct ActionRunner_ov024_021e2bd0;
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(struct ActionRunner_ov024_021e2bd0* actionRunner, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

static inline int inline_ov000_02169850(int arg0) {
	return arg0 >= 0 && arg0 <= 3;
}

// USA: ApplyDazzleStatus_ov024_021e43e0
extern "C" ARM unsigned long long ApplyDazzleStatus_ov024_021e43e0(struct Struct_ov024_021e43e0* actionRunner, int attackerIndex, int targetIndex, struct Struct_ov024_021e43e0_2* action, int amount) {
	if (amount <= 0) return 0;
	GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
	if (!target) return 0;
	int roll = NextRandomMax((struct Random*)actionRunner->pBattle_10_, 100);
	float hitChance;
	if (inline_ov000_02169850(attackerIndex)) {
		hitChance = action->minHitChance_14_7_;
	} else {
		hitChance = action->enemyHitChance_14_0_;
	}
	struct Struct_ov024_021e43e0_3* stats = (struct Struct_ov024_021e43e0_3*)target->currentStats_;
	float chance = hitChance * (stats->dazzleSusceptibility_46_ / 100.0f);
	int messageId = 0;
	union { struct { int unknown_0_; int unknown_4_; }; unsigned long long unknown1_0_; } resultFlags;
	resultFlags.unknown_0_ = 0;
	resultFlags.unknown_4_ = 0;
	int dazzleType = action->dazzleType_32_;
	if (func_02088840((unsigned char*)target->currentStats_) && roll < chance) {
		messageId = func_ov024_021e9198(actionRunner, targetIndex, dazzleType, 1);
		if (!messageId) messageId = 0xf5;
		if (CanPlayStatusDamageAnimation_ov024_021eb4b0((int)actionRunner, ((struct Struct_ov024_021e43e0_3*)target->currentStats_)->statusFlags_14_, 0x40)) {
			SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x2b);
		}
		SetDazzle_02088854((unsigned char*)target->currentStats_);
		((struct Struct_ov024_021e43e0_3*)target->currentStats_)->dazzleType_22_6_ = (unsigned char)dazzleType;
	}
	void* extraResult = AddExtraTargetResult_ov024_021e8ca0((struct ActionRunner_ov024_021e2bd0*)actionRunner, messageId);
	if (extraResult) {
		SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, extraResult, target, 0, 0, 0, 0);
	}
	return 0;
}
