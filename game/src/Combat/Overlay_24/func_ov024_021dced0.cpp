#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int func_02088890(unsigned char* arg0);
struct Struct_ov024_021dced0_2;
extern "C" int IsSpellcastingBlocked_ov024_021dd010(struct Struct_ov024_021dced0_2* combatant);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void func_020888a4(unsigned char* arg0);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void ClearMessageOfAvoidedEffect_ov024_021e8bf0(void* actionRunner, void* target, unsigned short* messageId);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021dced0_3 {
    unsigned int firstMessageId_0_0_ : 10;
    unsigned int secondMessageId_1_2_ : 10;
    unsigned int thirdMessageId_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};
struct Struct_ov024_021dced0_4 { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };
struct Struct_ov024_021dced0_5 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; char unknown_14_[0x75 - 0x14]; unsigned char isEffectApplied_75_; };
struct Struct_ov024_021dced0 { char unknown_0_[0x20]; struct Struct_ov024_021dced0_3 unknown_20_; struct Struct_ov024_021dced0_3 unknown_24_; };

// USA: ApplySpellcastingBlockedEffect_ov024_021dced0
extern "C" ARM void* ApplySpellcastingBlockedEffect_ov024_021dced0(struct Struct_ov024_021dced0_5* arg0, int arg1, int arg2, struct Struct_ov024_021dced0* arg3, int arg4, int arg5, unsigned char arg6) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	unsigned short var1 = 0;
	if (func_02088890((unsigned char*)var0->currentStats_) && arg6) {
		if (IsSpellcastingBlocked_ov024_021dd010((struct Struct_ov024_021dced0_2*)var0)) {
			var1 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, 0x19, 0x1a);
		} else {
			var1 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->unknown_20_.thirdMessageId_2_4_, arg3->unknown_24_.firstMessageId_0_0_);
		}
		func_020888a4((unsigned char*)var0->currentStats_);
	} else {
		var1 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->unknown_24_.secondMessageId_1_2_, arg3->unknown_24_.thirdMessageId_2_4_);
		arg0->isEffectApplied_75_ = 0;
	}
	void* var2 = GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
	if (!var2) return 0;
	ClearMessageOfAvoidedEffect_ov024_021e8bf0(arg0, arg0->pTarget_c_, &var1);
	AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var2, var1);
	struct Struct_ov024_021dced0_4* var3 = (struct Struct_ov024_021dced0_4*)((char*)arg0->pTarget_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var2, var0, 0, 0, 0, var3->unknown_0_7_ != 0);
	return var2;
}
