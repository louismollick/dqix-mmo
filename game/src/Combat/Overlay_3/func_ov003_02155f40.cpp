#include <globaldefs.h>
enum { Enum_ov003_02155f40_336 = 0x150 };
enum { Enum_ov003_02155f40_2384 = 0x950 };
#include "GameState/GameState.h"

extern "C" void* GetSelectedVocation_ov003_02156034(void* abbey);

// USA: IsSelectedVocationCurrent_ov003_02155f40
extern "C" ARM int IsSelectedVocationCurrent_ov003_02155f40(void* abbey, int memberIndex) {
    GameState* gameState = GameState::GetInstance();
    GameObject* partyMember = gameState->GetPartyMemberByIndex(memberIndex);
    int isCurrent;
    if (partyMember != NULL) {
        void* partyMemberData = *(void**)((char*)partyMember + Enum_ov003_02155f40_336);
        int vocation = *(int*)((char*)partyMemberData + Enum_ov003_02155f40_2384);
        isCurrent = (vocation == (int)GetSelectedVocation_ov003_02156034(abbey)) ? 1 : 0;
    } else {
        isCurrent = 0;
    }
    return isCurrent;
}
