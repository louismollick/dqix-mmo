#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "Util/Random.h"

extern "C" GameObject* GetEnemyByID_ov000_021536f8(int battle, int index);
extern "C" float GetHPRatio_ov024_021db358(GameObject* combatant);
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int PickRandomTarget_ov024_021ed890(struct Random** targetSelector, int* count, short* targetIndices);

struct Struct_ov024_021fecfc { short unknown_0_[8]; };
extern struct Struct_ov024_021fecfc gInitialEnemyCombatantIndices_ov024_021fecfc;

struct Struct_ov024_021f286c { char unknown_0_[0x2c]; short unknown_2c_; };
struct Struct_ov024_021f286c_2 { int unknown_0_; };

// USA: func_ov024_021f286c
extern "C" ARM int func_ov024_021f286c(Struct_ov024_021f286c_2* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	GameObject* var0 = GetEnemyByID_ov000_021536f8(arg0->unknown_0_, arg1);
	if (!var0) return 0;
	if (GetHPRatio_ov024_021db358(var0) < 0.5f) return 0;

	struct Struct_ov024_021fecfc var1 = gInitialEnemyCombatantIndices_ov024_021fecfc;
	int var2 = CollectEnemyCombatantIndices_ov000_0215eb1c(arg0->unknown_0_, var1.unknown_0_, 8, 1);
	if (var2 <= 0) return 0;

	*arg3 = 0;
	for (int var3 = 0; var3 < var2; var3++) {
		if (arg1 == var1.unknown_0_[var3]) continue;
		GameObject* var4 = GetCombatantByID(arg0->unknown_0_, var1.unknown_0_[var3]);
		if (!var4) continue;
		if (((Struct_ov024_021f286c*)var4->currentStats_)->unknown_2c_ >= 0) continue;
		if (GetHPRatio_ov024_021db358(var4) >= 0.5f) continue;
		int var5 = *arg3;
		*arg3 = var5 + 1;
		arg4[var5] = var1.unknown_0_[var3];
	}
	if (*arg3 <= 0) return 0;
	PickRandomTarget_ov024_021ed890((struct Random**)arg0, arg3, arg4);
	return 1;
}
