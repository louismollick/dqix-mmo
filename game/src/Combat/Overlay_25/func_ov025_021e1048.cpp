#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov025_021dfce0 {
    unsigned char combatantIndex_0_;
    unsigned char cellMark_1_;
    char unknown_2_[6];
    GameObject* pCombatant_8_;
};

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectAllEnemyCombatantIndices_ov000_0215ec1c(void* battle, short* indices, int maxCount, int arg3);
extern "C" int func_ov025_021dfbd4(int arg0);

// USA: CollectCombatantEntries_ov025_021e1048
extern "C" ARM int CollectCombatantEntries_ov025_021e1048(void* battle, Struct_ov025_021dfce0* combatants) {
    GameState* gameState = GameState::GetInstance();
    short combatantIndices[12];
    int indexCount = 0;
    indexCount += CollectPartyCombatantIndices_ov000_0215e9fc(battle, combatantIndices, 12, indexCount);
    indexCount += CollectAllEnemyCombatantIndices_ov000_0215ec1c(battle, combatantIndices + indexCount, 12 - indexCount, 0);
    int combatantCount = 0;
    for (int i = 0; i < indexCount; i++) {
        GameObject* combatant = gameState->GetCombatantByIndex(combatantIndices[i]);
        if (combatant == 0 || combatant->obj3D_.pModel_ == 0) {
            continue;
        }
        combatants[combatantCount].combatantIndex_0_ = combatantIndices[i];
        combatants[combatantCount].cellMark_1_ = func_ov025_021dfbd4(combatantIndices[i]);
        combatants[combatantCount].pCombatant_8_ = combatant;
        combatantCount++;
    }
    return combatantCount;
}
