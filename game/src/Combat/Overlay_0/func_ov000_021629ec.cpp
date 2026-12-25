#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x218
#else
#define REGION_OFFSET_0 0x29c
#endif

#include "GameState/GameState.h"

struct Combatant_02048c90;
extern "C" void ClearCombatantPath_02048c90(struct Combatant_02048c90* combatant);
extern "C" void StopCombatantSidestep_02049ae4(unsigned char* combatant);
extern "C" void SetCombatantTarget_02049458(unsigned char* combatant, unsigned char targetIndex);
extern "C" void func_0204947c(unsigned char* arg0, unsigned char arg1);
extern "C" void SetCombatantReservedCell_020493dc(unsigned char* combatant, unsigned char cell);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectAllEnemyCombatantIndices_ov000_0215ec1c(int battle, short* indices, int maxCount, int arg3);

struct Struct_ov000_021629ec {
    char unknown_0_[REGION_OFFSET_0];
    int pBattle_29c_;
};

// USA: ResetAllCombatantMovement_ov000_021629ec
extern "C" ARM void ResetAllCombatantMovement_ov000_021629ec(struct Struct_ov000_021629ec* battleScene) {
    GameState* gameState = GameState::GetInstance();
    short combatantIndices[12];
    int combatantCount = 0;
    combatantCount = combatantCount + CollectPartyCombatantIndices_ov000_0215e9fc(battleScene->pBattle_29c_, combatantIndices, 0xc, combatantCount);
    combatantCount = combatantCount + CollectAllEnemyCombatantIndices_ov000_0215ec1c(battleScene->pBattle_29c_, combatantIndices + combatantCount, 0xc - combatantCount, 0);
    for (int i = 0; i < combatantCount; i++) {
        GameObject* combatant = gameState->GetCombatantByIndex(combatantIndices[i]);
        if (combatant) {
            ClearCombatantPath_02048c90((struct Combatant_02048c90*)combatant);
            StopCombatantSidestep_02049ae4((unsigned char*)combatant);
            SetCombatantTarget_02049458((unsigned char*)combatant, 0xff);
            func_0204947c((unsigned char*)combatant, 0xff);
            SetCombatantReservedCell_020493dc((unsigned char*)combatant, 0xff);
        }
    }
}
