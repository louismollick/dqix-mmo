#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: GetPartyTrickSlot_02039730
extern "C" ARM int GetPartyTrickSlot_02039730(void* protagonist, int slotIndex) {
    char* partyBytes = (char*)GetParty_02010828((GameState*)(GameState::GetInstance())) + slotIndex;
    return partyBytes[0x2c8d];
}
