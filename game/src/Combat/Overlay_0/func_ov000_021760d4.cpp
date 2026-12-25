#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* FindPartyMemberPanel_ov000_02161318(void*, int);

// USA: RefreshPartyMemberPanelPoisonTypes_ov000_021760d4
extern "C" ARM void RefreshPartyMemberPanelPoisonTypes_ov000_021760d4(void* battleUI) {
    GameState* gameState = GameState::GetInstance();
    int i;
    for (i = 0; i < 4; i++) {
        void* panel = FindPartyMemberPanel_ov000_02161318(battleUI, i);
        if (panel != NULL) {
            GameObject* combatant = gameState->GetCombatantByIndex(i);
            if (combatant != NULL) {
                void* stats = combatant->currentStats_;
                unsigned short poisonTypeWord = *(unsigned short*)((char*)stats + 0x22);
                int shiftedPoisonType = poisonTypeWord << 30;
                *(unsigned char*)((char*)panel + 0x2f) = (unsigned char)((unsigned int)shiftedPoisonType >> 30);
            }
        }
    }
}
