#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_020e7bfc { int objectIndices_0_[7]; };
extern struct Struct_020e7bfc data_020e7bfc;

struct Struct_02053cf8 {
    char unknown_0_[4];
    short objectIndex_4_;
};

// USA: UsePartyMemberRenderConfigDiffuseColor_02053cf8
extern "C" ARM void UsePartyMemberRenderConfigDiffuseColor_02053cf8(struct Struct_02053cf8* member) {
    GameState* gameState = GameState::GetInstance();
    ((Object3D*)member)->UseRenderConfigDiffuseColor();
    int partObjectIndexBase = member->objectIndex_4_ * 0xc;
    struct Struct_020e7bfc partObjectIndices = data_020e7bfc;
    partObjectIndices.objectIndices_0_[0] = partObjectIndexBase + 0x13;
    partObjectIndices.objectIndices_0_[1] = partObjectIndexBase + 0x14;
    partObjectIndices.objectIndices_0_[2] = partObjectIndexBase + 0x15;
    partObjectIndices.objectIndices_0_[3] = partObjectIndexBase + 0x1b;
    partObjectIndices.objectIndices_0_[4] = partObjectIndexBase + 0x1c;
    partObjectIndices.objectIndices_0_[5] = partObjectIndexBase + 0x1d;

    int* partObjectIndex = partObjectIndices.objectIndices_0_;
    while (*partObjectIndex >= 0) {
        GameObject* part = gameState->GetGameObjectByIndex(*partObjectIndex);
        if (part != 0) {
            ((Object3D*)part)->UseRenderConfigDiffuseColor();
        }
        partObjectIndex++;
    }
}
