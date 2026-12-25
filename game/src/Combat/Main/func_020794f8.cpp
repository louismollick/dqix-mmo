#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_020794f8 {
    Object3D obj3D_0_;
    char unknown_ac_[0xae - 0xac];
    short targetFacing_ae_;
};

extern "C" void SendFieldMonsterState_ov017_021c95ec(int zoneId, int slotIndex, int monsterId, int state, int targetObjectIndex,
                                    Vector3fix position, int targetFacing, int hasReachedOrLostTarget, int isStoppedByWall);

// USA: SendFieldMonsterIdleState_020794f8
extern "C" ARM void SendFieldMonsterIdleState_020794f8(struct Struct_020794f8* monster, int hasReachedOrLostTarget, int isStoppedByWall) {
    int zoneId = monster->obj3D_0_.GetField06();
    int slotIndex = monster->obj3D_0_.unknown_4_ - 0x70;
    int monsterId = monster->obj3D_0_.unknown_2_;
    Vector3fix position = monster->obj3D_0_.position_;
    short targetFacing = monster->targetFacing_ae_;
    slotIndex %= 12;
    if (slotIndex < 0 || slotIndex >= 12) {
        return;
    }
    SendFieldMonsterState_ov017_021c95ec(zoneId, slotIndex, monsterId, 1, -1, position, targetFacing, hasReachedOrLostTarget, isStoppedByWall);
}
