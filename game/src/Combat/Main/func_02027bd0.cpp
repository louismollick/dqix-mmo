#include <globaldefs.h>
#include "GameState/GameState.h"

extern int gPartyStatsCache_020fdcb0[][8];
extern int data_020fdcb8[][8];

// USA: GetPartyMemberHPLevel_02027bd0
extern "C" ARM int GetPartyMemberHPLevel_02027bd0(int memberIndex) {
    int currHP, maxHP;
    GameState* gameState;
    GameObject* member;
    float hpRatio;
    int isValidIndex;

    isValidIndex = (memberIndex >= 0) && (memberIndex <= 3);
    if (!isValidIndex) {
        return 1;
    }

    currHP = gPartyStatsCache_020fdcb0[memberIndex][0];
    maxHP = data_020fdcb8[memberIndex][0];
    if (currHP < 0) {
        return 1;
    }
    if (maxHP <= 0) {
        return 1;
    }

    gameState = GameState::GetInstance();
    member = gameState->GetPartyMemberByIndex(memberIndex);
    if (member == NULL) {
        return 1;
    }

    hpRatio = (float)currHP / (float)maxHP;
    if (hpRatio <= 0.0f) {
        return 2;
    }
    if (hpRatio <= 0.08f) {
        return 3;
    }
    if (hpRatio <= 0.25f) {
        return 4;
    }
    return 1;
}
