#include <globaldefs.h>
#include "std_library_functions.h"
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);

struct Struct_ov024_021f3368 { int unknown_0_; };
struct Struct_ov024_021feb7c { short unknown_0_[4]; };
extern struct Struct_ov024_021feb7c gInitialPartyCombatantIndices_ov024_021feb7c;

// USA: func_ov024_021f3368
extern "C" ARM int func_ov024_021f3368(struct Struct_ov024_021f3368* arg0, int arg1, int arg2, int* arg3, void* arg4) {
    struct Struct_ov024_021feb7c var0 = gInitialPartyCombatantIndices_ov024_021feb7c;
    int var1 = CollectPartyCombatantIndices_ov000_0215e9fc(arg0->unknown_0_, var0.unknown_0_, 4, 1);
    if (var1 <= 0) return 0;
    int var2 = 0;
    for (int var3 = 0; var3 < var1; var3++) {
        GameObject* var4 = GetCombatantByID(arg0->unknown_0_, var0.unknown_0_[var3]);
        if (var4 && var4->currentStats_->primaryStats.attack != 0 && var4->currentStats_->attackBuff > -2) {
            var2 = 1;
            break;
        }
    }
    if (!var2) return 0;
    *arg3 = var1;
    memcpy(arg4, var0.unknown_0_, 8);
    return 1;
}
