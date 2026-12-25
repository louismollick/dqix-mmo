#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "Util/Random.h"
#include "GameState/GameState.h"

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int PickRandomTarget_ov024_021ed890(struct Random** targetSelector, int* count, short* targetIndices);

struct Struct_ov024_021feb1c { short unknown_0_[4]; };
extern struct Struct_ov024_021feb1c gInitialPartyCombatantIndices_ov024_021feb1c;

// USA: func_ov024_021f57a8
extern "C" ARM int func_ov024_021f57a8(int* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	struct Struct_ov024_021feb1c var0 = gInitialPartyCombatantIndices_ov024_021feb1c;
	int var1 = CollectPartyCombatantIndices_ov000_0215e9fc(*arg0, var0.unknown_0_, 4, 1);
	if (var1 <= 0) {
		return 0;
	}

	*arg3 = 0;
	for (int var2 = 0; var2 < var1; var2++) {
		GameObject* var3 = GetCombatantByID(*arg0, var0.unknown_0_[var2]);
		if (!var3) continue;
		if (*((unsigned char*)var3->currentStats_ + 0x24) == 0) continue;
		int var4 = *arg3;
		*arg3 = var4 + 1;
		arg4[var4] = var0.unknown_0_[var2];
	}
	if (*arg3 <= 0) {
		return 0;
	}
	PickRandomTarget_ov024_021ed890((struct Random**)arg0, arg3, arg4);
	return 1;
}
