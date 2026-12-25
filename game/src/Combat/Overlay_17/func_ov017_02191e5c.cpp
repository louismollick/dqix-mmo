#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
struct PartyMember_0205faf4_11;
extern "C" int IsNPCCompanion_02061bd8(struct PartyMember_0205faf4_11* partyMember);

extern "C" void SetCombatantAlpha_ov017_021919c8(int gameResources, int combatantIndex, short alphaScale);
extern "C" void ApplyPartyMemberTint_ov017_0218fd34(int gameResources, int memberIndex, unsigned short color);
extern "C" void TintGameObjectPalette_ov017_0218f968(int gameResources, int objectIndex, unsigned short color);

// USA: func_ov017_02191e5c
extern "C" ARM void func_ov017_02191e5c(int arg0, int arg1, short arg2, unsigned char arg3, unsigned short arg4) {
	GameState* var0 = GameState::GetInstance();
	int var1 = (arg1 >= 0 && arg1 <= 3);
	if (var1) {
		if (!var0->GetPartyMemberByIndex(arg1)) return;
	}
	GameObject* var2 = var0->GetCombatantByIndex(arg1);
	if (!var2) return;
	SetCombatantAlpha_ov017_021919c8(arg0, arg1, arg2);
	var2->obj3D_.unknown_9c_ = arg4;
	((Object3D*)((unsigned char*)var2))->SetField9e(arg3);
	int var3 = (arg1 >= 0 && arg1 <= 3);
	if (var3) {
		GameObject* var4 = GetPartyMemberBaseByIndex_0200ff1c(var0, arg1);
		if (!var4) return;
		if (!IsNPCCompanion_02061bd8((struct PartyMember_0205faf4_11*)var4)) {
			ApplyPartyMemberTint_ov017_0218fd34(arg0, arg1, arg4);
			return;
		}
	}
	TintGameObjectPalette_ov017_0218f968(arg0, arg1, arg4);
}
