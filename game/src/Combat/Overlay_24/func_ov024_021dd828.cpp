#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int CanBeConfused_020883ac(unsigned char* stats);
struct Struct_ov024_021dd828;
extern "C" int SelectConfusionMessage_ov024_021e9320(struct Struct_ov024_021dd828* actionRunner, int targetIndex, int isApplied);
extern "C" int CanPlayStatusDamageAnimation_ov024_021eb4b0(int actionRunner, int statusFlags, int statusBit);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
extern "C" void SetConfusion_020883cc(unsigned char* stats);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void ClearMessageOfAvoidedEffect_ov024_021e8bf0(void* actionRunner, void* target, unsigned short* messageId);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, unsigned long long flags, int isCriticalHit);

struct Struct_ov024_021dd828_2 { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };
struct Struct_ov024_021dd828_3 { char unknown_0_[0x14]; int unknown_14_; };
struct Struct_ov024_021dd828_4 { char unknown_0_[0xc]; void* unknown_c_; void* pBattle_10_; int unknown_14_; char unknown_18_[0x75 - 0x18]; unsigned char unknown_75_; };

// USA: func_ov024_021dd828
extern "C" ARM void* func_ov024_021dd828(struct Struct_ov024_021dd828_4* arg0, int arg1, int arg2, int arg3, int arg4, int arg5, unsigned char arg6) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	int var1 = 0;
	if (CanBeConfused_020883ac((unsigned char*)var0->currentStats_) && arg6) {
		var1 = 1;
	} else {
		arg0->unknown_75_ = 0;
	}
	unsigned short var2 = SelectConfusionMessage_ov024_021e9320((struct Struct_ov024_021dd828*)arg0, arg2, var1);
	union { struct { int unknown_0_; int unknown_4_; }; unsigned long long unknown1_0_; } var3;
	var3.unknown_0_ = 0;
	var3.unknown_4_ = 0;
	if (var1) {
		if (CanPlayStatusDamageAnimation_ov024_021eb4b0((int)arg0, ((struct Struct_ov024_021dd828_3*)var0->currentStats_)->unknown_14_, 0x20)) {
			SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_, &var3, 0x2b);
		}
		SetConfusion_020883cc((unsigned char*)var0->currentStats_);
		SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_, &var3, 0x17);
		arg0->unknown_14_++;
	}
	void* var4 = GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
	if (!var4) return 0;
	ClearMessageOfAvoidedEffect_ov024_021e8bf0(arg0, arg0->unknown_c_, &var2);
	AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var4, var2);
	struct Struct_ov024_021dd828_2* var5 = (struct Struct_ov024_021dd828_2*)((char*)arg0->unknown_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var4, var0, 0, var3.unknown1_0_, var5->unknown_0_7_ != 0);
	return var4;
}
