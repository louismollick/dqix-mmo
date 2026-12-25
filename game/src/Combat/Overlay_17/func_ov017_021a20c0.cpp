#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: FindFreeFieldMonsterObjectIndex_ov017_021a20c0
extern "C" ARM int FindFreeFieldMonsterObjectIndex_ov017_021a20c0(int unused, int slotIndex, int objectCount) {
    GameState* gameState = GameState::GetInstance();
    if (objectCount > 0xc) objectCount = 0xc;
    int firstObjectIndex = slotIndex * 0xc;
    firstObjectIndex = firstObjectIndex + 0x70;
    for (int i = 0; i < objectCount; i++) {
        GameObject* object = gameState->GetGameObjectByIndex(i + firstObjectIndex);
        if (object != NULL) {
            short monsterId = object->obj3D_.unknown_2_;
            if (monsterId < 0) return i + firstObjectIndex;
        }
    }
    return -1;
}
