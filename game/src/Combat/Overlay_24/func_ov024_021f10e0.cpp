#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
struct Struct_ov024_021ed9dc { void* pBattle_0_; };
extern "C" int IsSpellcasterWithoutReflect_ov024_021ed9dc(struct Struct_ov024_021ed9dc* targetSelector, int combatantIndex);

struct Struct_ov024_021fef0c { short unknown_0_[8]; };
extern struct Struct_ov024_021fef0c gInitialPartyCombatantIndices_ov024_021fef0c;

// USA: func_ov024_021f10e0
extern "C" ARM int func_ov024_021f10e0(struct Struct_ov024_021ed9dc* arg0, int arg1, int arg2, int* arg3, void* arg4) {
    struct Struct_ov024_021fef0c var0 = gInitialPartyCombatantIndices_ov024_021fef0c;
    int var1 = CollectPartyCombatantIndices_ov000_0215e9fc((int)arg0->pBattle_0_, var0.unknown_0_, 4, 1);
    if (var1 <= 0) return 0;

    int var2 = 0;
    int var3;
    for (var3 = 0; var3 < var1; var3++) {
        if (IsSpellcasterWithoutReflect_ov024_021ed9dc(arg0, var0.unknown_0_[var3])) {
            var2 = 1;
            break;
        }
    }
    if (!var2) return 0;

    *arg3 = var1;
    memcpy(arg4, var0.unknown_0_, 0x10);
    return 1;
}
