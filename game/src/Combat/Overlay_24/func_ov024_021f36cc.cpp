#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "Util/Random.h"

extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int IsAsleep_020882f8(unsigned char* currentStats);
struct Struct_ov024_021da670_7;
extern "C" int IsParalysed_ov024_021da9b0(struct Struct_ov024_021da670_7* combatant);
struct Struct_ov024_021de124;
extern "C" int IsConfused_ov024_021de25c(struct Struct_ov024_021de124* combatant);
struct Struct_ov024_021da670_8;
extern "C" int IsInactive_ov024_021da9c8(struct Struct_ov024_021da670_8* combatant);
struct Struct_ov024_021dd028_5;
extern "C" int HasSuperHighTension_ov024_021dd260(struct Struct_ov024_021dd028_5* combatant);
extern "C" int PickRandomTarget_ov024_021ed890(struct Random** targetSelector, int* count, short* targetIndices);

struct Struct_ov024_021fedec { short unknown_0_[8]; };
extern struct Struct_ov024_021fedec gInitialEnemyCombatantIndices_ov024_021fedec;

// USA: func_ov024_021f36cc
extern "C" ARM int func_ov024_021f36cc(int* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	struct Struct_ov024_021fedec var0 = gInitialEnemyCombatantIndices_ov024_021fedec;

	int var1 = CollectEnemyCombatantIndices_ov000_0215eb1c(*arg0, var0.unknown_0_, 8, 1);
	if (var1 <= 0) return 0;

	*arg3 = 0;
	for (int var2 = 0; var2 < var1; var2++) {
		if (arg1 == var0.unknown_0_[var2]) continue;
		GameObject* var3 = GetCombatantByID(*arg0, var0.unknown_0_[var2]);
		if (!var3) continue;
		if (IsAsleep_020882f8((unsigned char*)var3->currentStats_)) continue;
		if (IsParalysed_ov024_021da9b0((struct Struct_ov024_021da670_7*)var3)) continue;
		if (IsConfused_ov024_021de25c((struct Struct_ov024_021de124*)var3)) continue;
		if (IsInactive_ov024_021da9c8((struct Struct_ov024_021da670_8*)var3)) continue;
		if (HasSuperHighTension_ov024_021dd260((struct Struct_ov024_021dd028_5*)var3)) continue;
		int var4 = *arg3;
		*arg3 = var4 + 1;
		arg4[var4] = var0.unknown_0_[var2];
	}
	if (*arg3 <= 0) return 0;
	PickRandomTarget_ov024_021ed890((struct Random**)arg0, arg3, arg4);
	return 1;
}
