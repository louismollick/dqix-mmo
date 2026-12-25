#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov000_02167e6c_672 = 0x21c, Enum_ov000_02167e6c_2385 = 0xb41 };
#else
enum { Enum_ov000_02167e6c_672 = 0x2a0, Enum_ov000_02167e6c_2385 = 0x951 };
#endif
#include "GameState/GameState.h"

extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" void func_02049d6c(GameObject* arg0);
extern "C" void StopCombatantSidestep_02049ae4(unsigned char* combatant);

// USA: MoveAllCombatantsToLineupPositions_ov000_02167e6c
extern "C" ARM void MoveAllCombatantsToLineupPositions_ov000_02167e6c(unsigned char* battleScene) {
    GameState* gameState = GameState::GetInstance();
    for (int i = 0; i < 4; i++) {
        if (IsPartyMemberInBattle_020a35e0(*(unsigned char**)(battleScene + Enum_ov000_02167e6c_672), i)) {
            GameObject* combatant = gameState->GetCombatantByIndex(i);
            if (combatant) {
                func_02049d6c(combatant);
                StopCombatantSidestep_02049ae4((unsigned char*)combatant);
            }
        }
    }
    for (int i = 0xc0; i < 0xc8; i++) {
        GameObject* combatant = gameState->GetCombatantByIndex(i);
        if (combatant) {
            func_02049d6c(combatant);
            StopCombatantSidestep_02049ae4((unsigned char*)combatant);
        }
    }
    unsigned char stagingFlags = *(unsigned char*)(battleScene + 0x5000 + Enum_ov000_02167e6c_2385);
    stagingFlags = (stagingFlags & ~3) | 1;
    *(unsigned char*)(battleScene + 0x5000 + Enum_ov000_02167e6c_2385) = stagingFlags;
}
