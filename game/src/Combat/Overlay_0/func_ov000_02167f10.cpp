#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov000_02167f10_672 = 0x21c, Enum_ov000_02167f10_22865 = 0x5b41 };
#else
enum { Enum_ov000_02167f10_672 = 0x2a0, Enum_ov000_02167f10_22865 = 0x5951 };
#endif
#include "GameState/GameState.h"

struct Struct_02049e88;
extern "C" void PlaceCombatantOnCellInstantly_02049e88(struct Struct_02049e88* combatant);
extern "C" void StopCombatantSidestep_02049ae4(unsigned char* combatant);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);

// USA: PlaceAllCombatantsOnCells_ov000_02167f10
extern "C" ARM void PlaceAllCombatantsOnCells_ov000_02167f10(unsigned char* battleScene) {
    GameState* gameState = GameState::GetInstance();
    GameObject* combatant;
    int combatantIndex;
    for (combatantIndex = 0; combatantIndex < 4; combatantIndex++) {
        if (IsPartyMemberInBattle_020a35e0(*(unsigned char**)(battleScene + Enum_ov000_02167f10_672), combatantIndex & 0xff)) {
            combatant = gameState->GetCombatantByIndex(combatantIndex);
            if (combatant) {
                PlaceCombatantOnCellInstantly_02049e88((struct Struct_02049e88*)combatant);
                StopCombatantSidestep_02049ae4((unsigned char*)combatant);
            }
        }
    }
    for (combatantIndex = 0xc0; combatantIndex < 0xc8; combatantIndex++) {
        combatant = gameState->GetCombatantByIndex(combatantIndex);
        if (combatant) {
            PlaceCombatantOnCellInstantly_02049e88((struct Struct_02049e88*)combatant);
            StopCombatantSidestep_02049ae4((unsigned char*)combatant);
        }
    }
    battleScene[Enum_ov000_02167f10_22865] &= ~0x3;
}
