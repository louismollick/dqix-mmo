#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" void func_ov017_021bdb78(int arg0);
extern "C" void func_ov017_02191e5c(int arg0, int arg1, short arg2, unsigned char arg3, unsigned short arg4);

extern "C" void func_ov017_0218f80c(int arg0, int arg1);

// USA: RefreshCombatantTint_ov017_02191f4c
extern "C" ARM void RefreshCombatantTint_ov017_02191f4c(int gameResources, int combatantIndex) {
#if defined(jpn)
 enum {Enum_ov017_02191f4c_396=0x180};
#else
 enum {Enum_ov017_02191f4c_396=0x18c};
#endif
	GameState* gameState = GameState::GetInstance();
	GameObject* combatant = gameState->GetCombatantByIndex(combatantIndex);
	if (!combatant) return;
	GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, combatantIndex);
	if (member != NULL && (*(int*)((char*)member + Enum_ov017_02191f4c_396) & 0x40)) {
		func_ov017_021bdb78(combatantIndex);
		return;
	}
	func_ov017_02191e5c(gameResources, combatantIndex, 0x1000, 0, 0);
	int isPartyMemberIndex = (combatantIndex >= 0 && combatantIndex <= 3);
	if (isPartyMemberIndex) {
		func_ov017_0218f80c(gameResources, combatantIndex);
	}
}
