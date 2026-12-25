#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

struct Combatant_02049b54_2;
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" Vector3i GetCombatantLineupPosition_02049b54(struct Combatant_02049b54_2* combatant);

struct Struct_ov000_02182c34 { short unknown_0_[8]; };
extern struct Struct_ov000_02182c34 gInitialEnemyCombatantIndices_ov000_02182c34;

// USA: func_ov000_0215cda0
extern "C" ARM int func_ov000_0215cda0(void* arg0) {
    struct Struct_ov000_02182c34 var0 = gInitialEnemyCombatantIndices_ov000_02182c34;
    int var1 = -1;
    int var2 = CollectEnemyCombatantIndices_ov000_0215eb1c(arg0, var0.unknown_0_, 8, 1);
    Vector3i var3;
    for (int var4 = 0; var4 < var2; var4++) {
        short var5 = var0.unknown_0_[var4];
        GameState* var6 = GameState::GetInstance();
        GameObject* var7 = var6->GetCombatantByIndex(var5);
        if (var7 != NULL) {
            Vector3i var8 = GetCombatantLineupPosition_02049b54((struct Combatant_02049b54_2*)var7);
            if (var1 > 0) {
                if (var8.x < var3.x) {
                    var3 = var8;
                    var1 = var0.unknown_0_[var4];
                }
            } else {
                var1 = var0.unknown_0_[var4];
                var3 = var8;
            }
        }
    }
    return var1;
}
