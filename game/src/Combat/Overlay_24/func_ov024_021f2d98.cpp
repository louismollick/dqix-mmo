#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Overlay_0/GetCombatantByID.h"

extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(int battle, short* indices, int maxCount, int filterFlags);
struct Struct_ov024_021e4604;
extern "C" int func_ov024_021e47dc(struct Struct_ov024_021e4604* arg0);
extern "C" int PickRandomTarget_ov024_021ed890(struct Random** targetSelector, int* count, short* targetIndices);

struct Struct_ov024_021f2d98 { int unknown_0_; };
struct Struct_ov024_021fed3c { short unknown_0_[8]; };
extern struct Struct_ov024_021fed3c gInitialEnemyCombatantIndices_ov024_021fed3c;

// USA: func_ov024_021f2d98
extern "C" ARM int func_ov024_021f2d98(struct Struct_ov024_021f2d98* arg0, int arg1, int arg2, int* arg3, short* arg4) {
    struct Struct_ov024_021fed3c var0 = gInitialEnemyCombatantIndices_ov024_021fed3c;

    int var1 = CollectEnemyCombatantIndices_ov000_0215eb1c(arg0->unknown_0_, var0.unknown_0_, 8, 1);
    if (var1 <= 0) return 0;

    *arg3 = 0;
    for (int var2 = 0; var2 < var1; var2++) {
        GameObject* var3 = GetCombatantByID(arg0->unknown_0_, var0.unknown_0_[var2]);
        if (!var3) continue;
        if (func_ov024_021e47dc((struct Struct_ov024_021e4604*)var3)) continue;
        int var4 = *(unsigned char*)((char*)var3->currentStats_ + 0x48);
        if (var4 <= 0) continue;
        int var5 = *arg3;
        *arg3 = var5 + 1;
        arg4[var5] = var0.unknown_0_[var2];
    }

    if (*arg3 <= 0) return 0;
    PickRandomTarget_ov024_021ed890((struct Random**)arg0, arg3, arg4);
    return 1;
}
