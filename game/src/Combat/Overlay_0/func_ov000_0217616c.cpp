#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void SendPartyMemberStatusValues_ov017_021c9d2c(int memberIndex, int currHP, int maxHP, int currMP, int maxMP, int statusFlags, int keptTension, int updateDeathState, int recalculateStats);

// USA: SendPartyMemberPanelStats_ov000_0217616c
extern "C" ARM void SendPartyMemberPanelStats_ov000_0217616c(char* panel) {
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), *(int*)(panel + 0x4c));
    if (member == 0) {
        return;
    }
    SendPartyMemberStatusValues_ov017_021c9d2c(*(int*)(panel + 0x4c), *(short*)(panel + 0xc), *(short*)(panel + 0x8), *(short*)(panel + 0xe),
                         *(short*)(panel + 0xa), *(int*)(panel + 0x28), 0, 0, 0);
}
