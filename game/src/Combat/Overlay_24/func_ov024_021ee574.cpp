#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int GetEnragedTarget_ov024_021edf00(int* targetSelector, int actorIndex, short* targetIndices);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" void ChooseEnemyActionTargets_ov024_021ed8c0(void* targetSelector, int actorIndex, int action, int* count, short* targetIndices);

struct Struct_ov024_021da9b0 { char unknown_0_[0x14]; int statusFlags_14_; };
struct Struct_ov024_021da670_7 { char unknown_0_[0x138]; struct Struct_ov024_021da9b0* pCurrentStats_138_; };
extern "C" int IsParalysed_ov024_021da9b0(struct Struct_ov024_021da670_7* combatant);
extern "C" int IsReflecting_ov024_021eda60(GameObject* combatant);

extern unsigned short gInitialCandidateCombatantIndices_ov024_021feb3c;

// USA: func_ov024_021ee574
extern "C" ARM int func_ov024_021ee574(int* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	short var0[4];
	short* var1 = var0;
	unsigned short* var2 = &gInitialCandidateCombatantIndices_ov024_021feb3c;
	int var3 = 4;
	do {
		short* var4 = var1++;
		*var4 = *var2++;
	} while (--var3);

	int var5 = GetEnragedTarget_ov024_021edf00(arg0, arg1, var0);
	if (var5 <= 0) {
		var5 = CollectPartyCombatantIndices_ov000_0215e9fc(*arg0, var0, 4, 1);
		if (var5 <= 0) return 0;
	}

	*arg3 = 0;
	for (int var6 = 0; var6 < var5; var6++) {
		GameObject* var7 = GetCombatantByID(*arg0, var0[var6]);
		if (var7 && !IsParalysed_ov024_021da9b0((struct Struct_ov024_021da670_7*)var7) &&
		    !IsReflecting_ov024_021eda60(var7)) {
			arg4[*arg3] = var0[var6];
			*arg3 = *arg3 + 1;
		}
	}
	if (*arg3 < 2) {
		*arg3 = 0;
		return 0;
	}

	ChooseEnemyActionTargets_ov024_021ed8c0(arg0, arg1, arg2, arg3, arg4);
	return *arg4 >= 0 ? 1 : 0;
}
