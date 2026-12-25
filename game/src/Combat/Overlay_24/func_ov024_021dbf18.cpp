#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_ov024_021dbf18 {
	unsigned int unknown_0_0_ : 10;
	unsigned int unknown_1_2_ : 10;
	unsigned int unknown_2_4_ : 10;
	unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021dbf18_2 { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };
struct Struct_ov024_021dbf18_3 { char unknown_0_[0x1c]; struct Struct_ov024_021dbf18_2 unknown_1c_; };
struct Struct_ov024_021dbf18_4 { char unknown_0_[0xc]; struct Struct_ov024_021dbf18_3* pTarget_c_; void* pBattle_10_; int successCount_14_; };
struct Struct_ov024_021dbf18_5 { char unknown_0_[0x20]; struct Struct_ov024_021dbf18 unknown_20_; struct Struct_ov024_021dbf18 unknown_24_; };
struct Struct_ov024_021dbf18_6 { char unknown_0_[0x3b]; unsigned char unknown_3b_0_ : 1; unsigned char unknown_3b_1_ : 7; };

extern "C" unsigned long long ApplyActionAddedEffect_ov024_021e4b14(struct Struct_ov024_021dbf18_4* actionRunner, int attackerIndex, int targetIndex, struct Struct_ov024_021dbf18_5* action, int amount);
extern "C" int IsAsleep_020882f8(unsigned char* currentStats);
extern "C" void ClearSleep_02088390(void* stats);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
extern "C" int IsActionResultFlagSet_ov000_02159f18(void* battle, unsigned long long flags, int flagIndex);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, unsigned long long flags, int isCriticalHit);

// USA: ApplyWakeUpEffect_ov024_021dbf18
extern "C" ARM void* ApplyWakeUpEffect_ov024_021dbf18(struct Struct_ov024_021dbf18_4* arg0, int arg1, int arg2, struct Struct_ov024_021dbf18_5* arg3, int arg4, int arg5, unsigned char arg6) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	int var1 = 0;
	int var2 = 0;
	unsigned long long var3 = 0;
	if (arg6) {
		var3 = ApplyActionAddedEffect_ov024_021e4b14(arg0, arg1, arg2, arg3, 1);
		if (IsAsleep_020882f8((unsigned char*)var0->currentStats_)) {
			var1 = 0x40;
			ClearSleep_02088390(var0->currentStats_);
			if (var3 == 0) {
				SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_, &var3, 0x10);
			}
			((struct Struct_ov024_021dbf18_6*)var0->currentStats_)->unknown_3b_0_ = 1;
			var2 = 1;
			arg0->successCount_14_++;
		}
	}
	if (IsActionResultFlagSet_ov000_02159f18(arg0->pBattle_10_, var3, 0x19)) {
		if (!var2) {
			arg0->successCount_14_++;
			var2 = 1;
		}
		var1 = 0x173;
	}
	if (!var2) {
		var1 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->unknown_24_.unknown_1_2_, arg3->unknown_24_.unknown_2_4_);
	}
	void* var4 = GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
	if (!var4) return 0;
	AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var4, var1);
	SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var4, var0, 0, var3, arg0->pTarget_c_->unknown_1c_.unknown_0_7_ != 0);
	return var4;
}
