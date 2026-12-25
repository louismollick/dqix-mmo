#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02010088;
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int HasLeftBattle_ov000_02153c0c(GameObject* combatant);

struct Struct_ov000_0215ec80 {
    unsigned short unknown_0_;
    unsigned char enemySlots_2_[8];
    unsigned char enemyCount_a_0_ : 4;
    unsigned char unknown_a_4_ : 4;
    unsigned char unknown_b_[0x18 - 0xb];
};

struct Struct_ov000_0215ec80_2 {
    unsigned char unknown_0_[0x81b4];
    struct Struct_ov000_0215ec80 enemyGroups_81b4_[1];
};

// USA: CollectEnemyGroupSlotCombatantIndices_ov000_0215ec80
extern "C" ARM int CollectEnemyGroupSlotCombatantIndices_ov000_0215ec80(struct Struct_ov000_0215ec80_2* battle, short* indices, int maxCount, int groupIndex, int filterFlags) {
    int count = 0;
    int i;
    for (i = 0; i < battle->enemyGroups_81b4_[groupIndex].enemyCount_a_0_; i++) {
        short combatantIndex = (short)(battle->enemyGroups_81b4_[groupIndex].enemySlots_2_[i] + 0xc0);
        GameObject* combatant = GameState::GetInstance()->GetCombatantByIndex(combatantIndex);
        if (combatant == NULL) continue;
        if (HasLeftBattle_ov000_02153c0c(combatant)) continue;
        if ((filterFlags & 1) && IsDead_02010088((struct Struct_02010088*)combatant)) continue;
        indices[count++] = combatantIndex;
        if (count == maxCount) return count;
    }
    return count;
}
