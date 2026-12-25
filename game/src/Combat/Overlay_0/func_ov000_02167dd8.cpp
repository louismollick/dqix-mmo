#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov000_02167dd8_672 = 0x21c, Enum_ov000_02167dd8_2385 = 0xb41 };
#else
enum { Enum_ov000_02167dd8_672 = 0x2a0, Enum_ov000_02167dd8_2385 = 0x951 };
#endif
#include "GameState/GameState.h"

extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" void func_02049e00(void);

// USA: MoveAllCombatantsToCellPositions_ov000_02167dd8
extern "C" ARM void MoveAllCombatantsToCellPositions_ov000_02167dd8(unsigned char* battleScene) {
    GameState* gameState = GameState::GetInstance();
    for (int i = 0; i < 4; i++) {
        if (IsPartyMemberInBattle_020a35e0(*(unsigned char**)(battleScene + Enum_ov000_02167dd8_672), i)) {
            if (gameState->GetCombatantByIndex(i)) func_02049e00();
        }
    }
    for (int i = 0xc0; i < 0xc8; i++) {
        if (gameState->GetCombatantByIndex(i)) func_02049e00();
    }
    unsigned char stagingFlags = *(unsigned char*)(battleScene + 0x5000 + Enum_ov000_02167dd8_2385);
    stagingFlags = (stagingFlags & ~3) | 2;
    *(unsigned char*)(battleScene + 0x5000 + Enum_ov000_02167dd8_2385) = stagingFlags;
}
