#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* FindPartyMemberPanel_ov000_02161318(void* battleUI, int memberIndex);
extern "C" void RefreshPartyMemberPanelCommandText_ov000_02170db0(void* panel);

// USA: RefreshChangedPartyMemberPanels_ov000_02174514
extern "C" ARM void RefreshChangedPartyMemberPanels_ov000_02174514(void* battleUI) {
    GameState* gameState = GameState::GetInstance();
    int i;
    for (i = 0; i < 4; i++) {
        GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
        if (member == NULL) continue;
        void* panel = FindPartyMemberPanel_ov000_02161318(battleUI, i);
        if (panel != NULL) {
            int statusFlags = *(int*)(*(char**)((char*)member + 0x138) + 0x14);
            if (*(int*)((char*)panel + 0x28) != statusFlags) {
                *(int*)((char*)panel + 0x28) = statusFlags;
                RefreshPartyMemberPanelCommandText_ov000_02170db0(panel);
            }
        }
    }
}
