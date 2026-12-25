#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* FindPartyMemberPanel_ov000_02161318(void* battleUI, int memberIndex);

// USA: SyncPartyMemberPanelStatusFlags_ov000_02175754
extern "C" ARM void SyncPartyMemberPanelStatusFlags_ov000_02175754(void* battleUI) {
    GameState* gameState = GameState::GetInstance();
    int i;
    for (i = 0; i < 4; i++) {
        void* panel = FindPartyMemberPanel_ov000_02161318(battleUI, i);
        if (panel) {
            int memberIndex = *(int*)((char*)panel + 0x4c);
            GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
            if (member) {
                *(int*)((char*)panel + 0x28) = *(int*)((char*)member->currentStats_ + 0x14);
            }
        }
    }
}
