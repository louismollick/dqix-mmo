#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "std_library_functions.h"

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, unsigned short* indices, int maxCount, int filterFlags);
struct Struct_ov024_021df454_2;
extern "C" int IsDazzled_ov024_021df6ec(struct Struct_ov024_021df454_2* combatant);

extern unsigned short data_ov024_021fea5c;

// USA: func_ov024_021f4ed4
#pragma opt_common_subs off
extern "C" ARM int func_ov024_021f4ed4(int* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	unsigned short var0[4];
	unsigned short* var1 = var0;
	unsigned short* var2 = &data_ov024_021fea5c;
	int var3 = 4;
	do {
		unsigned short* var4 = var1++;
		*var4 = *var2++;
	} while (--var3);

	int var5 = CollectPartyCombatantIndices_ov000_0215e9fc(*arg0, var0, 4, 1);
	if (var5 <= 0) return 0;

	*arg3 = 0;
	for (int var6 = 0; var6 < var5; var6++) {
		GameObject* var7 = GetCombatantByID(*arg0, *(short*)&var0[var6]);
		if (!var7) continue;
		if (IsDazzled_ov024_021df6ec((struct Struct_ov024_021df454_2*)var7)) continue;
		int var8 = *((unsigned char*)var7->currentStats_ + 0x46);
		if (var8 <= 0) continue;
		int var9 = *arg3;
		*arg3 = var9 + 1;
		arg4[var9] = *(short*)&var0[var6];
	}
	if (*arg3 <= 0) return 0;
	if (*arg3 * 3 < var5 * 2) return 0;

	*arg3 = var5;
	memcpy(arg4, var0, 8);
	return 1;
}
