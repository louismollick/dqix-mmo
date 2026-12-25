#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02049efc_2;

struct Struct_ov000_02162cbc_3 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    char unknown_18_[0x22 - 0x18];
    unsigned short unknown_22_0_ : 2;
    unsigned short unknown_22_2_ : 4;

    unsigned int inline_ov000_02162cbc() { return statusFlags_14_; }
    unsigned char inline_ov000_02162cbc_2() { return unknown_22_2_; }
    unsigned char inline_ov000_02162cbc_3() { return unknown_22_0_; }
};

struct Struct_ov000_02162cbc {
    char unknown_0_[0xc1];
    unsigned char flagsAndIdlePose_c1_;
    char unknown_c2_[0x138 - 0xc2];
    Struct_ov000_02162cbc_3* pCurrentStats_138_;
};

struct Struct_ov000_02162cbc_2 {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x29c];
#endif
    void* pBattle_29c_;
};

extern "C" int CollectCombatantIndices_ov000_02153e40(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" void SetCombatantOffBattlefieldIfDead_02049efc(struct Struct_02049efc_2* combatant);
extern "C" void UpdateCombatantStatusDisplay_ov000_02162dc4(Struct_ov000_02162cbc_2* battleScene, GameObject* actor, Struct_ov000_02162cbc* combatant, unsigned int statusFlags,
                                    int inactiveCause, int poisonType, unsigned long long resultFlags, int isStoredResult);

// USA: UpdateAllCombatantStatusDisplays_ov000_02162cbc
extern "C" ARM void UpdateAllCombatantStatusDisplays_ov000_02162cbc(Struct_ov000_02162cbc_2* battleScene) {
    GameState* gameState = GameState::GetInstance();
    short combatantIndices[12];
    int combatantCount = CollectCombatantIndices_ov000_02153e40(battleScene->pBattle_29c_, combatantIndices, 0xc, 0);
    for (int i = 0; i < combatantCount; i++) {
        Struct_ov000_02162cbc* combatant = (Struct_ov000_02162cbc*)gameState->GetCombatantByIndex(combatantIndices[i]);
        if (!combatant) continue;
        SetCombatantOffBattlefieldIfDead_02049efc((struct Struct_02049efc_2*)combatant);
        if (combatant->pCurrentStats_138_->statusFlags_14_ & 1) continue;
        combatant->flagsAndIdlePose_c1_ &= ~0xf0;
        UpdateCombatantStatusDisplay_ov000_02162dc4(battleScene, NULL, combatant, combatant->pCurrentStats_138_->inline_ov000_02162cbc(), combatant->pCurrentStats_138_->inline_ov000_02162cbc_2(), combatant->pCurrentStats_138_->inline_ov000_02162cbc_3(), 0, 0);
    }
}
