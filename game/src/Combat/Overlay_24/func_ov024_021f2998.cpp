#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int GetEnragedTarget_ov024_021edf00(int* targetSelector, int actorIndex, short* targetIndices);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" void ChooseEnemyActionTargets_ov024_021ed8c0(void* targetSelector, int actorIndex, int action, int* count, short* targetIndices);

struct Struct_ov024_021e05e4 { char unknown_0_[0x18]; int unknown_18_; };
struct Struct_ov024_021e04e0 { char unknown_0_[0x138]; struct Struct_ov024_021e05e4* pCurrentStats_138_; };
extern "C" int func_ov024_021e05e4(struct Struct_ov024_021e04e0* arg0);

struct Struct_ov024_021f2998 { char unknown_0_[0x2e]; short unknown_2e_; };

extern unsigned short gInitialCandidateCombatantIndices_ov024_021fea4c;

// USA: func_ov024_021f2998
extern "C" ARM int func_ov024_021f2998(int* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	short var0[4];
	short* var1 = var0;
	unsigned short* var2 = &gInitialCandidateCombatantIndices_ov024_021fea4c;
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
		if (var7 && func_ov024_021e05e4((struct Struct_ov024_021e04e0*)var7)
			&& arg1 != ((struct Struct_ov024_021f2998*)var7->currentStats_)->unknown_2e_) {
			int var8 = *arg3;
			*arg3 = var8 + 1;
			arg4[var8] = var0[var6];
		}
	}
	if (*arg3 <= 0) return 0;

	ChooseEnemyActionTargets_ov024_021ed8c0(arg0, arg1, arg2, arg3, arg4);
	return 1;
}
