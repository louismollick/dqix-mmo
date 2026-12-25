#include <globaldefs.h>
#include "GameState/GameState.h"

extern int data_ov017_021d6298[14];

// USA: SetCombatantAlpha_ov017_021919c8
extern "C" ARM void SetCombatantAlpha_ov017_021919c8(int gameResources, int combatantIndex, short alphaScale) {
	int objectIndices[14];
	struct Struct_ov017_021919c8 { int objectIndices_0_[14]; };
	*(struct Struct_ov017_021919c8*)objectIndices = *(struct Struct_ov017_021919c8*)data_ov017_021d6298;
	int partIndexOffset = combatantIndex * 12;
	objectIndices[0] = combatantIndex;
	objectIndices[1] = partIndexOffset + 0x13;
	objectIndices[2] = partIndexOffset + 0x14;
	objectIndices[3] = partIndexOffset + 0x15;
	objectIndices[4] = partIndexOffset + 0x16;
	objectIndices[5] = partIndexOffset + 0x17;
	objectIndices[6] = partIndexOffset + 0x18;
	objectIndices[7] = partIndexOffset + 0x19;
	objectIndices[8] = partIndexOffset + 0x1a;
	objectIndices[9] = partIndexOffset + 0x1b;
	objectIndices[10] = partIndexOffset + 0x1c;
	objectIndices[11] = partIndexOffset + 0x1d;
	GameState* gameState = GameState::GetInstance();
	for (int i = 0; objectIndices[i] > -1; i++) {
		GameObject* object = gameState->GetGameObjectByIndex(objectIndices[i]);
		if (object) {
			((Object3D*)((unsigned char*)object))->SetAlphaScaleFactor(alphaScale);
		}
	}
}
