#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: GetPattyMemberByIndex_ov003_02160bd0
extern "C" ARM void* GetPattyMemberByIndex_ov003_02160bd0(void* unused, int index) {
    if (index < 0) return NULL;
    void* party = GetParty_02010828(GameState::GetInstance());
    return (char*)party + 0xf80 + index * 0x23c;
}
