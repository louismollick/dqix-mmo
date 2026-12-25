#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_020885b4;
extern "C" int IsPoisoned_020885b4(struct Struct_020885b4* stats);
struct Struct_02088514;
extern "C" int IsEnvenomated_02088514(struct Struct_02088514* stats);
struct Struct_02088644;
extern "C" void ClearPoison_02088644(struct Struct_02088644* stats);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, unsigned long long flags, int isCriticalHit);

struct Struct_ov024_021dbc64_3 {
	unsigned int unknown_0_0_ : 10;
	unsigned int unknown_1_2_ : 10;
	unsigned int unknown_2_4_ : 10;
	unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021dbc64_4 { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };
struct Struct_ov024_021dbc64_5 { char unknown_0_[0x1c]; struct Struct_ov024_021dbc64_4 unknown_1c_; };
struct Struct_ov024_021dbc64 {
	char unknown_0_[0xc];
	struct Struct_ov024_021dbc64_5* pTarget_c_;
	void* pBattle_10_;
	int successCount_14_;
	char unknown_18_[0x75 - 0x18];
	unsigned char isEffectApplied_75_;
};
struct Struct_ov024_021dbc64_2 { char unknown_0_[0x24]; struct Struct_ov024_021dbc64_3 unknown_24_; };

// USA: ApplyCurePoisonEffect_ov024_021dbc64
extern "C" ARM void* ApplyCurePoisonEffect_ov024_021dbc64(struct Struct_ov024_021dbc64* arg0, int arg1, int arg2, struct Struct_ov024_021dbc64_2* arg3, int arg4, int arg5, unsigned char arg6) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	union { struct { int unknown_0_; int unknown_4_; }; unsigned long long unknown1_0_; } var1;
	var1.unknown_0_ = 0;
	var1.unknown_4_ = 0;
	int var2;
	if ((IsPoisoned_020885b4((struct Struct_020885b4*)var0->currentStats_) || IsEnvenomated_02088514((struct Struct_02088514*)var0->currentStats_)) && arg6 != 0) {
		var2 = 0x54;
		ClearPoison_02088644((struct Struct_02088644*)var0->currentStats_);
		SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_, &var1, 0x11);
		arg0->successCount_14_++;
	} else {
		var2 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->unknown_24_.unknown_1_2_, arg3->unknown_24_.unknown_2_4_);
		arg0->isEffectApplied_75_ = 0;
	}
	void* var3 = GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
	if (!var3) return 0;
	AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var3, var2);
	SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var3, var0, 0, var1.unknown1_0_, arg0->pTarget_c_->unknown_1c_.unknown_0_7_ != 0);
	return var3;
}
