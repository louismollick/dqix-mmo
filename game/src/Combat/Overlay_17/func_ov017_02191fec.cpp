#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* FindCombatantAppearanceFlags_ov017_0219219c(char* gameResources, int combatantIndex);
extern "C" int func_ov017_021920dc(int arg0, int arg1);

// USA: RequestCombatantStatusLooks_ov017_02191fec
extern "C" ARM int RequestCombatantStatusLooks_ov017_02191fec(int gameResources, int combatantIndex) {
    int isTintAllowed = 1;
    GameState* gameState = GameState::GetInstance();
    GameObject* combatant = gameState->GetCombatantByIndex(combatantIndex);
    if (combatant != NULL && (*(int*)((char*)combatant->currentStats_ + 0x14) & 0x1000000)) {
        if (FindCombatantAppearanceFlags_ov017_0219219c((char*)gameResources, combatantIndex) != 0) {
            unsigned char* superHighTensionUpdateFlags = (unsigned char*)FindCombatantAppearanceFlags_ov017_0219219c((char*)gameResources, combatantIndex);
            if (superHighTensionUpdateFlags) *superHighTensionUpdateFlags |= 1;
            unsigned char* superHighTensionLookFlags = (unsigned char*)FindCombatantAppearanceFlags_ov017_0219219c((char*)gameResources, combatantIndex);
            if (superHighTensionLookFlags) *superHighTensionLookFlags |= 4;
        }
        isTintAllowed = 0;
    }
    if (func_ov017_021920dc(gameResources, combatantIndex) != 0) {
        if (FindCombatantAppearanceFlags_ov017_0219219c((char*)gameResources, combatantIndex) != 0) {
            unsigned char* vanishUpdateFlags = (unsigned char*)FindCombatantAppearanceFlags_ov017_0219219c((char*)gameResources, combatantIndex);
            if (vanishUpdateFlags) *vanishUpdateFlags |= 1;
            unsigned char* vanishLookFlags = (unsigned char*)FindCombatantAppearanceFlags_ov017_0219219c((char*)gameResources, combatantIndex);
            if (vanishLookFlags) *vanishLookFlags |= 2;
        }
        isTintAllowed = 0;
    }
    return isTintAllowed;
}
