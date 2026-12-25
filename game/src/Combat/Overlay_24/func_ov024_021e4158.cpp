#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_02087b3c;
struct Struct_02087b90;
extern "C" int func_02087b3c(struct Struct_02087b3c* arg0, int arg1);
extern "C" int ChangeMagicalMightBuff_02087b90(struct Struct_02087b90* stats, int stages);
void UpdateCombatantMagicalMight(int unused, int combatantId);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
struct ActionRunner_ov024_021e2bd0;
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(struct ActionRunner_ov024_021e2bd0* actionRunner, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021e4158 { char unknown_0_[0xc]; void* unknown_c_; void* pBattle_10_; };
struct Struct_ov024_021e4158_2 { char unknown_0_[0x32]; short unknown_32_; };

// USA: func_ov024_021e4158
extern "C" ARM unsigned long long func_ov024_021e4158(struct Struct_ov024_021e4158* arg0, int arg1, int arg2, struct Struct_ov024_021e4158_2* arg3) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	int var1 = arg3->unknown_32_;
	if (var1 < -2) var1 = -2;
	if (var1 > 2) var1 = 2;
	int var2 = 0;
	if (var1 < 0) var2 = 1;
	int var3 = 0;
	int var4 = 0;
	if (func_02087b3c((struct Struct_02087b3c*)var0->currentStats_, (unsigned char)var2)) {
		var4 = ChangeMagicalMightBuff_02087b90((struct Struct_02087b90*)var0->currentStats_, (signed char)var1);
		UpdateCombatantMagicalMight((int)arg0->pBattle_10_, arg2);
		var3 = 1;
	}
	union { struct { int unknown_0_; int unknown_4_; }; unsigned long long unknown1_0_; } var5;
	var5.unknown_0_ = 0;
	var5.unknown_4_ = 0;
	if (var3) {
		int var6;
		if (var1 > 0) {
			switch (var4) {
			case 2: var6 = 0xd0; break;
			case 0: var6 = 0x1b7; break;
			default: var6 = 0xd1; break;
			}
		} else {
			switch (var4) {
			case -2: var6 = 0x1b6; break;
			case 0: var6 = 0x1b7; break;
			default: var6 = 0x1b5; break;
			}
		}
		SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_, &var5, 0x20);
		void* var7 = AddExtraTargetResult_ov024_021e8ca0((struct ActionRunner_ov024_021e2bd0*)arg0, var6);
		if (var7) {
			SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var7, var0, 0, 0, 0, 0);
		}
	}
	return var5.unknown1_0_;
}
