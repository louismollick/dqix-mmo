#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void GetPartyMemberObjectIndices_02010890(GameState* gameState, int* outMemberObjectIndices, int* outMemberCount);

// USA: UpdateLocalWirelessPartyMemberCount_0202c3e0
extern "C" ARM void UpdateLocalWirelessPartyMemberCount_0202c3e0(void* wireless) {
    GameState* gameState = GameState::GetInstance();
    int memberObjectIndices[4];
    int memberCount;
    GetPartyMemberObjectIndices_02010890(gameState, memberObjectIndices, &memberCount);
    *((unsigned char*)wireless + 0x1027) = (unsigned char)memberCount;
}
