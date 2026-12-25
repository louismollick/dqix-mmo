#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02053dc0;
struct Struct_ov024_021f8628_2 {
    short actionId_0_;
    unsigned char targetIndex_2_;
    unsigned char targetGroup_3_;
};
extern "C" struct Struct_ov024_021f8628_2* GetBattleCommand_02053dc0(struct Struct_02053dc0* partyMember);

extern "C" GameObject* GetEnemyByID_ov000_021536f8(int battle, int index);

struct Struct_02010088_2 { char unknown_0_[0x14]; int statusFlags_14_; };
struct Struct_02010088 { char unknown_0_[0x138]; struct Struct_02010088_2* pCurrentStats_138_; };
extern "C" int IsDead_02010088(struct Struct_02010088* object);

extern "C" float GetHPRatio_ov024_021db358(GameObject* combatant);

struct Struct_ov024_021f8628 {
    unsigned char unknown_0_;
    unsigned char unknown_1_0_ : 4;
    unsigned char enemyGroupCount_1_4_ : 2;
    char unknown_2_[4];
    unsigned char enemySlots_6_[8];
    unsigned char enemyCount_e_0_ : 4;
    char unknown_f_[9];
};

// USA: CommandAttackOnWeakestEnemy_ov024_021f8628
extern "C" ARM int CommandAttackOnWeakestEnemy_ov024_021f8628(char** tacticAI, void* memberIndex, struct Struct_02053dc0* partyMember, unsigned short* chosenActionId) {
    struct Struct_ov024_021f8628_2* command = GetBattleCommand_02053dc0(partyMember);
    if (!command) return 0;

    int targetIndex = 0;
    float lowestHPRatio = 1.1f;
    int targetGroup = 0;
    int hasTarget = 0;
    struct Struct_ov024_021f8628* enemyGroups = (struct Struct_ov024_021f8628*)(*tacticAI + 0x81b0);
    for (int i = 0; i < enemyGroups->enemyGroupCount_1_4_; i++) {
        for (int j = 0; j < enemyGroups[i].enemyCount_e_0_; j++) {
            GameObject* enemy = GetEnemyByID_ov000_021536f8((int)*tacticAI, (short)(enemyGroups[i].enemySlots_6_[j] + 0xc0));
            if (enemy == 0) continue;
            if (IsDead_02010088((struct Struct_02010088*)enemy)) continue;
            if (GetHPRatio_ov024_021db358(enemy) < lowestHPRatio) {
                lowestHPRatio = GetHPRatio_ov024_021db358(enemy);
                targetGroup = i;
                targetIndex = enemyGroups[i].enemySlots_6_[j] + 0xc0;
                hasTarget = 1;
            }
        }
    }
    if (!hasTarget) return 0;

    command->actionId_0_ = 1;
    command->targetIndex_2_ = targetIndex;
    command->targetGroup_3_ = targetGroup;
    *chosenActionId = 1;
    return 1;
}
