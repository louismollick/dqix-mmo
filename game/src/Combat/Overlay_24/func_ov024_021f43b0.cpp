#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "std_library_functions.h"

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, unsigned short* indices, int maxCount, int filterFlags);
extern "C" int IsReverseCycleOnFewMembers_ov024_021ede2c(void* targetSelector);
struct Struct_020885b4;
extern "C" int IsPoisoned_020885b4(struct Struct_020885b4* stats);

extern unsigned short gInitialPartyCombatantIndices_ov024_021fec3c;

struct Struct_ov024_021f43b0 { int unknown_0_; };

// USA: func_ov024_021f43b0
extern "C" ARM int func_ov024_021f43b0(struct Struct_ov024_021f43b0* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	short var0[4];
	unsigned short* var1 = (unsigned short*)var0;
	unsigned short* var2 = &gInitialPartyCombatantIndices_ov024_021fec3c;
	int var3 = 4;
	do {
		unsigned short* var4 = var1++;
		*var4 = *var2++;
	} while (--var3);

	int var5 = CollectPartyCombatantIndices_ov000_0215e9fc(arg0->unknown_0_, (unsigned short*)var0, 4, 1);
	if (var5 <= 0) return 0;
	if (!IsReverseCycleOnFewMembers_ov024_021ede2c(arg0)) return 0;

	*arg3 = 0;
	for (int var6 = 0; var6 < var5; var6++) {
		GameObject* var7 = GetCombatantByID(arg0->unknown_0_, var0[var6]);
		if (!var7) continue;
		if (IsPoisoned_020885b4((struct Struct_020885b4*)var7->currentStats_)) continue;
		int var8 = *arg3;
		*arg3 = var8 + 1;
		arg4[var8] = var0[var6];
	}
	if (*arg3 <= 0) return 0;
	*arg3 = var5;
	memcpy(arg4, var0, 8);
	return 1;
}
