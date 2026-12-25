#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov002_021548c4 {
    char unknown_0_[4];
    unsigned short currHP_4_;
};

// USA: RestorePartyMemberHP_ov002_021548c4
extern "C" ARM short RestorePartyMemberHP_ov002_021548c4(void* actionContext, int memberIndex, int amount, unsigned char* outResult) {
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    if (member == 0) {
        return 0;
    }

    unsigned short maxHP = member->baseStats_->primaryStats.maxHP;
    unsigned short currHP = (*(struct Struct_ov002_021548c4**)((char*)member + 0x130))->currHP_4_;
    int newHP = currHP + amount;
    int restored;

    if (newHP >= maxHP) {
        restored = maxHP - currHP;
        if (restored == 0) {
            *outResult = 0;
        } else {
            *outResult = 3;
        }
    } else {
        *outResult = 3;
        restored = newHP - currHP;
    }

    (*(struct Struct_ov002_021548c4**)((char*)member + 0x130))->currHP_4_ = currHP + restored;
    return (short)restored;
}
