#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "Util/Random.h"
#include "std_library_functions.h"

extern "C" GameObject* GetEnemyByID_ov000_021536f8(int battle, int index);
struct Struct_ov024_021f0b84;
extern "C" int func_ov024_021f0d0c(struct Struct_ov024_021f0b84* arg0);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(int battle, short* indices, int maxCount, int filterFlags);
struct Struct_ov024_021ed9dc;
extern "C" int IsSpellcasterWithoutReflect_ov024_021ed9dc(struct Struct_ov024_021ed9dc* targetSelector, int combatantIndex);
extern "C" int PickRandomTarget_ov024_021ed890(struct Random** targetSelector, int* count, short* targetIndices);

struct Struct_ov024_021f0b84_2 { int unknown_0_; };
struct Struct_ov024_021fee7c { short unknown_0_[8]; };
extern struct Struct_ov024_021fee7c gInitialCombatantIndices_ov024_021fee7c;

// USA: func_ov024_021f0b84
extern "C" ARM int func_ov024_021f0b84(struct Struct_ov024_021f0b84_2* arg0, int arg1, int arg2, int* arg3, short* arg4) {
    GameObject* var0 = GetEnemyByID_ov000_021536f8(arg0->unknown_0_, arg1);
    if (!var0) return 0;
    if (!func_ov024_021f0d0c((struct Struct_ov024_021f0b84*)var0)) return 0;

    int var1 = 0;
    struct Struct_ov024_021fee7c var2 = gInitialCombatantIndices_ov024_021fee7c;
    int var3 = CollectPartyCombatantIndices_ov000_0215e9fc(arg0->unknown_0_, var2.unknown_0_, 4, 1);
    if (var3 <= 0) return 0;
    for (int var4 = 0; var4 < var3; var4++) {
        if (IsSpellcasterWithoutReflect_ov024_021ed9dc((struct Struct_ov024_021ed9dc*)arg0, var2.unknown_0_[var4])) {
            var1 = 1;
            break;
        }
    }
    if (!var1) return 0;

    memset(var2.unknown_0_, -1, sizeof(var2));
    var3 = CollectEnemyCombatantIndices_ov000_0215eb1c(arg0->unknown_0_, var2.unknown_0_, 8, 1);
    if (var3 <= 0) return 0;

    *arg3 = 0;
    for (int var5 = 0; var5 < var3; var5++) {
        GameObject* var6 = GetCombatantByID(arg0->unknown_0_, var2.unknown_0_[var5]);
        if (!var6) continue;
        if (var6->currentStats_->spellResistanceBuff_5a_2_ >= 2) continue;
        int var7 = *arg3;
        *arg3 = var7 + 1;
        arg4[var7] = var2.unknown_0_[var5];
    }
    if (*arg3 <= 0) return 0;
    PickRandomTarget_ov024_021ed890((struct Random**)arg0, arg3, arg4);
    return 1;
}
