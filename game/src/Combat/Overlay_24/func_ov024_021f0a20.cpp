#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "Util/Random.h"
#include "std_library_functions.h"

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(int battle, short* indices, int maxCount, int filterFlags);
struct Struct_ov024_021ed9dc;
extern "C" int IsSpellcasterWithoutReflect_ov024_021ed9dc(struct Struct_ov024_021ed9dc* targetSelector, int combatantIndex);
extern "C" int PickRandomTarget_ov024_021ed890(struct Random** targetSelector, int* count, short* targetIndices);

struct Struct_ov024_021f0a20 { int unknown_0_; };
struct Struct_ov024_021fee5c { short unknown_0_[8]; };
extern struct Struct_ov024_021fee5c gInitialCombatantIndices_ov024_021fee5c;

// USA: func_ov024_021f0a20
extern "C" ARM int func_ov024_021f0a20(struct Struct_ov024_021f0a20* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	int var0 = 0;
	struct Struct_ov024_021fee5c var1 = gInitialCombatantIndices_ov024_021fee5c;
	int var2 = CollectPartyCombatantIndices_ov000_0215e9fc(arg0->unknown_0_, var1.unknown_0_, 4, 1);
	if (var2 <= 0) return 0;

	for (int var3 = 0; var3 < var2; var3++) {
		if (IsSpellcasterWithoutReflect_ov024_021ed9dc((struct Struct_ov024_021ed9dc*)arg0, var1.unknown_0_[var3])) {
			var0 = 1;
			break;
		}
	}
	if (!var0) return 0;

	memset(&var1, -1, sizeof(var1));
	var2 = CollectEnemyCombatantIndices_ov000_0215eb1c(arg0->unknown_0_, var1.unknown_0_, 8, 1);
	if (var2 <= 0) return 0;

	*arg3 = 0;
	for (int var4 = 0; var4 < var2; var4++) {
		GameObject* var5 = GetCombatantByID(arg0->unknown_0_, var1.unknown_0_[var4]);
		if (!var5) continue;
		if (var5->currentStats_->spellResistanceBuff_5a_2_ >= 2) continue;
		int var6 = *arg3;
		*arg3 = var6 + 1;
		arg4[var6] = var1.unknown_0_[var4];
	}

	if (*arg3 <= 0) return 0;
	PickRandomTarget_ov024_021ed890((struct Random**)arg0, arg3, arg4);
	return 1;
}
