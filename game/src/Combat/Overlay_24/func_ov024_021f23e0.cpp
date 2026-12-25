#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"
#include "std_library_functions.h"

extern "C" int GetEnragedTarget_ov024_021edf00(int* targetSelector, int actorIndex, short* targetIndices);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" void ChooseEnemyActionTargets_ov024_021ed8c0(void* targetSelector, int actorIndex, int action, int* count, short* targetIndices);
extern unsigned short data_ov024_021fea9c[4];

// USA: func_ov024_021f23e0
extern "C" ARM int func_ov024_021f23e0(int* arg0, unsigned char arg1, void* arg2,
    int* arg3, short* arg4) {
    short var0[4];
    short* var1 = var0;
    unsigned short* var2 = data_ov024_021fea9c;
    int var3 = 4;
    do {
        short* var4 = var1++;
        *(unsigned short*)var4 = *var2++;
    } while (--var3);
    int var5 = GetEnragedTarget_ov024_021edf00(arg0, arg1, var0);
    if (var5 <= 0) {
        var5 = CollectPartyCombatantIndices_ov000_0215e9fc(*arg0, var0, 4, 1);
        if (var5 <= 0) return 0;
    }
    *arg3 = 0;
    for (int var6 = 0; var6 < var5; var6++) {
        GameObject* var7 = GetCombatantByID(*arg0, var0[var6]);
        if (var7) {
            if (var7->currentStats_->spellResistanceBuff_5a_2_ > -2) {
                int var8 = *arg3;
                *arg3 = var8 + 1;
                arg4[var8] = var0[var6];
            }
        }
    }
    if (*arg3 <= 0) return 0;
    ChooseEnemyActionTargets_ov024_021ed8c0(arg0, arg1, (int)arg2, arg3, arg4);
    return 1;
}
