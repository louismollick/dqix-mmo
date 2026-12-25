#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_020d738c {
    unsigned short unknown_0_0_ : 2;
    unsigned short inactiveCause_0_2_ : 4;
    unsigned short unknown_0_6_ : 10;
};

extern "C" void SetCombatantStatusEffect_020d6f9c(void* combatantSlots, int combatantIndex, int effectId);

// USA: ShowCombatantStatusEffects_020d738c
extern "C" ARM void ShowCombatantStatusEffects_020d738c(void* combatantSlots) {
    GameState* gameState = GameState::GetInstance();
    int i;
    for (i = 0; i < 0xc; i++) {
        int combatantIndex = i;
        if (i > 3) {
            combatantIndex = i + 0xbc;
        }
        GameObject* combatant = gameState->GetCombatantByIndex(combatantIndex);
        struct ModifiableCombatStats* currentStats;
        unsigned short statusFlags;
        int inactiveCause;
        unsigned short currHP;
        if (combatant == NULL) {
            continue;
        }
        currentStats = combatant->currentStats_;
        statusFlags = *(unsigned int*)currentStats->unk1;
        inactiveCause = ((struct Struct_020d738c*)(currentStats->unk1 + 0xE))->inactiveCause_0_2_;
        currHP = currentStats->primaryStats.currHP;
        if (statusFlags & 1) {
            continue;
        }
        if (currHP == 0) {
            continue;
        }
        if (statusFlags & 2) {
            SetCombatantStatusEffect_020d6f9c(combatantSlots, combatantIndex, 0);
            continue;
        }
        if (statusFlags & 0x10) {
            SetCombatantStatusEffect_020d6f9c(combatantSlots, combatantIndex, 1);
            continue;
        }
        if (statusFlags & 8) {
            SetCombatantStatusEffect_020d6f9c(combatantSlots, combatantIndex, 3);
            continue;
        }
        if (statusFlags & 0x20) {
            SetCombatantStatusEffect_020d6f9c(combatantSlots, combatantIndex, 4);
            continue;
        }
        if ((statusFlags & 0x80000) && inactiveCause == 6) {
            SetCombatantStatusEffect_020d6f9c(combatantSlots, combatantIndex, 2);
        }
    }
}
