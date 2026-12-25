#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_ov024_021da670_7;
extern "C" int IsParalysed_ov024_021da9b0(struct Struct_ov024_021da670_7* combatant);
extern "C" void ClearParalysis_020882dc(void* stats);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
struct ActionRunner_ov024_021e2bd0;
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(struct ActionRunner_ov024_021e2bd0* actionRunner, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021e32f4 { char unknown_0_[0xc]; void* unknown_c_; void* pBattle_10_; };
struct Struct_ov024_021e32f4_2 { unsigned char unknown_0_0_ : 1; unsigned char unknown_0_1_ : 7; };

// USA: func_ov024_021e32f4
extern "C" ARM unsigned long long func_ov024_021e32f4(struct Struct_ov024_021e32f4* arg0, int arg1, int arg2) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	union { struct { int unknown_0_; int unknown_4_; }; unsigned long long unknown1_0_; } var1;
	var1.unknown_0_ = 0;
	var1.unknown_4_ = 0;
	if (IsParalysed_ov024_021da9b0((struct Struct_ov024_021da670_7*)var0)) {
		ClearParalysis_020882dc((void*)var0->currentStats_);
		SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_, &var1, 0x1a);
		((struct Struct_ov024_021e32f4_2*)((char*)var0->currentStats_ + 0x3b))->unknown_0_0_ = 1;
		void* var2 = AddExtraTargetResult_ov024_021e8ca0((struct ActionRunner_ov024_021e2bd0*)arg0, 0x1f9);
		if (var2) {
			SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var2, var0, 0, 0, 0, 0);
		}
	}
	return var1.unknown1_0_;
}
