#include <globaldefs.h>

extern "C" int GetEnragedTarget_ov024_021edf00(int* targetSelector, int actorIndex, short* targetIndices);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int HasEnemyTrait_ov000_02156068(void* battle, int combatantIndex, int kind, int traitType);
extern "C" void ChooseEnemyActionTargets_ov024_021ed8c0(void* targetSelector, int actorIndex, int action, int* count, short* targetIndices);

extern unsigned short gInitialCandidateCombatantIndices_ov024_021febe4;

// USA: func_ov024_021f22d8
extern "C" ARM int func_ov024_021f22d8(int* arg0, int arg1, int arg2, int* arg3, short* arg4) {
	short var0[4];
	short* var1 = var0;
	unsigned short* var2 = &gInitialCandidateCombatantIndices_ov024_021febe4;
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
		if (HasEnemyTrait_ov000_02156068((void*)*arg0, var0[var6], 0, 1)) {
			int var7 = *arg3;
			*arg3 = var7 + 1;
			arg4[var7] = var0[var6];
		}
	}
	if (*arg3 <= 0) return 0;

	ChooseEnemyActionTargets_ov024_021ed8c0(arg0, arg1, arg2, arg3, arg4);
	return 1;
}
