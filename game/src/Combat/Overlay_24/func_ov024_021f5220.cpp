#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "Util/Random.h"

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, unsigned short* indices, int maxCount, int filterFlags);
struct Struct_ov024_021df454_2;
extern "C" int IsDazzled_ov024_021df6ec(struct Struct_ov024_021df454_2* combatant);
extern "C" int PickRandomTarget_ov024_021ed890(struct Random** targetSelector, int* count, short* targetIndices);

extern unsigned short data_ov024_021feb64;

// USA: func_ov024_021f5220
extern "C" ARM int func_ov024_021f5220(int* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	unsigned short var0[4];
	unsigned short* var1 = &data_ov024_021feb64;
	unsigned short* var2 = var0;
	int var3 = 4;
	do {
		unsigned short* var4 = var2++;
		*var4 = *var1++;
	} while (--var3);

	int var5 = CollectPartyCombatantIndices_ov000_0215e9fc(*arg0, var0, 4, 1);
	if (var5 <= 0) return 0;

	*arg3 = 0;
	for (int var6 = 0; var6 < var5; var6++) {
		GameObject* var7 = GetCombatantByID(*arg0, *(short*)&var0[var6]);
		if (!var7) continue;
		if (IsDazzled_ov024_021df6ec((struct Struct_ov024_021df454_2*)var7)) continue;
		int var8 = *arg3;
		*arg3 = var8 + 1;
		arg4[var8] = *((short*)var0 + var6);
	}
	if (*arg3 > 0) {
		PickRandomTarget_ov024_021ed890((struct Random**)arg0, arg3, arg4);
		return 1;
	}
	return 0;
}
