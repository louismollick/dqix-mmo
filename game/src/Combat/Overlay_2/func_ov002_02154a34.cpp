#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasPartyMemberHP_ov002_02154a34
extern "C" ARM int HasPartyMemberHP_ov002_02154a34(void* actionContext, int memberIndex) {
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    if (!member) {
        return 0;
    }
    int* status = *(int**)((char*)member + 0x130);
    int currHP = *(unsigned short*)((char*)status + 0x4);
    int hasHP = 0;
    if (currHP > 0) {
        hasHP = 1;
    }
    return hasHP;
}
