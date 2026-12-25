#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: IsPartyMemberInBattle_ov002_02154b94
extern "C" ARM int IsPartyMemberInBattle_ov002_02154b94(void* arg0, int memberIndex) {
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    if (!member) {
        return 0;
    }
    int battleId = *(unsigned short*)((char*)member + 0x100
#if defined(jpn)
        + 0xa6);
#else
        + 0xb2);
#endif
    if (battleId != 0) {
        return 1;
    }
    return 0;
}
