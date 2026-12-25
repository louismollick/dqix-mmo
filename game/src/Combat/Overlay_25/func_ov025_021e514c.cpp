#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "World/Object3D.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct BattleAction_ov000_0215440c_2;
struct BattleAction_ov000_0215440c;
struct Struct_02033834;
struct Vector3i;
extern "C" struct BattleAction_ov000_0215440c_2* GetActionActor_ov000_02160094(struct BattleAction_ov000_0215440c_2* action, int index);
extern "C" struct BattleAction_ov000_0215440c* GetActionTarget_ov000_021600f8(struct BattleAction_ov000_0215440c* action, int index);
extern "C" int CollectObjectIndicesBySelector_ov000_021820bc(void* battle, int action, int selector, int indices);
extern "C" void* func_020100bc(GameState* arg0);
extern "C" int GetCameraYaw_0202e7f0(void* camera);
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);
extern "C" void SetObject3DRotation_0203db34(unsigned char* object, int x, int y, int z);
extern "C" void* __clear(void* arg0, int arg1);

static inline fix32_t inline_02061c04_5(fix32_t arg0, fix32_t arg1) {
    return (int)(((long long)arg0 * arg1 + 0x800) >> 12);
}

struct Struct_ov025_021e514c_4 {
    Vector3fix offset_0_;
    Vector3fix targetToEye_c_;
    Vector3fix eye_18_;
    Vector3fix target_24_;
};

struct Struct_ov025_021e514c_5 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
};

struct Struct_ov025_021e514c {
    char unknown_0_[0xe];
    short combatantIndex_e_;
};

struct Struct_ov025_021e514c_2 {
    char unknown_0_[8];
    unsigned char selector_8_;
    unsigned char placement_9_;
    unsigned char unknown_a_;
    unsigned char heightMode_b_;
    int maxHeight_c_;
    int minHeight_10_;
    Vector3fix unknown_14_;
    unsigned char isFacingReversed_20_;
};

struct Struct_ov025_021e514c_3 {
    unsigned short flags_0_;
    char unknown_2_[0x42];
    Vector3fix position_44_;
    Vector3fix rotation_50_;
};

// USA: RunBACTPlaceObjectsCommand_ov025_021e514c
extern "C" ARM int RunBACTPlaceObjectsCommand_ov025_021e514c(struct Struct_ov025_021e514c_2* command, struct BattleAction_ov000_0215440c_2* action, int motionQueue, void* battle) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov025_021e514c_5* actor = (struct Struct_ov025_021e514c_5*)GetActionActor_ov000_02160094(action, 0);
    struct Struct_ov025_021e514c* target = (struct Struct_ov025_021e514c*)GetActionTarget_ov000_021600f8((struct BattleAction_ov000_0215440c*)action, 0);
    int objectIndices[8];
    int objectCount = CollectObjectIndicesBySelector_ov000_021820bc(battle, (int)action, command->selector_8_, (int)objectIndices);
    Vector3fix position;
    __clear(&position, sizeof(position));
    int yaw = 0;
    int side = 0;
    unsigned char isActorPartyMember = 0;
    unsigned char isTargetPartyMember = 0;
    int* objectIndex;
    int i;

    if (actor) {
        int isActorInParty;
        if (actor->combatantIndex_20_ <= 3) isActorInParty = 1; else isActorInParty = 0;
        isActorPartyMember = isActorInParty;
    }
    if (target) {
        int isTargetInParty = 0;
        if (target->combatantIndex_e_ >= 0 && target->combatantIndex_e_ <= 3) isTargetInParty = 1;
        isTargetPartyMember = isTargetInParty;
    }

    switch (command->placement_9_) {
    case 1:
        if (isActorPartyMember) side = 1; else side = 2;
        break;
    case 2:
        if (isTargetPartyMember) side = 1; else side = 2;
        break;
    case 5:
        if (isActorPartyMember) side = 2; else side = 1;
        break;
    case 6:
        if (isTargetPartyMember) side = 2; else side = 1;
        break;
    case 3: {
        void* camera = func_020100bc(gameState);
        if (camera) {
            Matrix4x3 cameraRotation = RotationMatrixY(GetCameraYaw_0202e7f0(camera));
            Mat4x3_ApplyToVector(&command->unknown_14_, &cameraRotation, &position);
        }
        break;
    }
    case 4:
    case 11: {
        if (actor == 0 || target == 0) return 1;
        GameObject* targetObject = gameState->GetGameObjectByIndex(target->combatantIndex_e_);
        if (!targetObject) return 1;
        Struct_ov025_021e514c_3* targetView = (Struct_ov025_021e514c_3*)targetObject;
        fix32_t radius = targetObject->obj3D_.GetRadius();
        int targetYaw = targetView->rotation_50_.y;
        if (command->placement_9_ == 4) command->unknown_14_.z = command->unknown_14_.z + (radius >> 1);
        else command->unknown_14_.z = command->unknown_14_.z - (radius >> 1);
        if (command->heightMode_b_ == 1) {
            fix32_t halfHeight = targetObject->obj3D_.GetHeight() >> 1;
            command->unknown_14_.y = halfHeight;
            if (command->maxHeight_c_ < command->unknown_14_.y) command->unknown_14_.y = command->maxHeight_c_;
            else if (command->unknown_14_.y < command->minHeight_10_) command->unknown_14_.y = command->minHeight_10_;
        }
        Matrix4x3 targetRotation = RotationMatrixY(targetYaw);
        Vector3fix placedPosition;
        Mat4x3_ApplyToVector(&command->unknown_14_, &targetRotation, &placedPosition);
        Vector3fix targetPosition = targetView->position_44_;
        Vector3fix_Add(&placedPosition, &targetPosition, &placedPosition);
        int facingYaw = fix32ReduceAngle0To2Pi(targetYaw + 0x3244);
        for (i = 0, objectIndex = objectIndices; i < objectCount; i++, objectIndex++) {
            GameObject* object = gameState->GetGameObjectByIndex(*objectIndex);
            if (object) {
                *(Vector3i*)(&object->obj3D_.position_.x) = *(Vector3i const*)((int*)&placedPosition);
                if (((Struct_ov025_021e514c_3*)object)->flags_0_ & 2) {
                    SetFacingInstantly_02033874((struct Struct_02033834*)object, facingYaw);
                } else {
                    SetObject3DRotation_0203db34((unsigned char*)object, 0, facingYaw, 0);
                }
            }
        }
        return 1;
    }
    case 7: {
        int referenceIndices[12];
        CollectObjectIndicesBySelector_ov000_021820bc(battle, (int)action, command->unknown_a_, (int)referenceIndices);
        GameObject* referenceObject = gameState->GetGameObjectByIndex(referenceIndices[0]);
        if (referenceObject) {
            *(Vector3i*)((int*)&position) = *(Vector3i const*)(&referenceObject->obj3D_.position_.x);
            yaw = ((Struct_ov025_021e514c_3*)referenceObject)->rotation_50_.y;
        }
        break;
    }
    case 10: {
        GameObject* actorObject = gameState->GetGameObjectByIndex(actor->combatantIndex_20_);
        if (actorObject) {
            *(Vector3i*)((int*)&position) = *(Vector3i const*)(&actorObject->obj3D_.position_.x);
            position.y = position.y + (actorObject->obj3D_.GetHeight() >> 1);
            yaw = ((Struct_ov025_021e514c_3*)actorObject)->rotation_50_.y;
        }
        break;
    }
    case 8: {
        int* cameraData = (int*)func_020100bc(gameState);
        if (!cameraData) return 1;
        Struct_ov025_021e514c_4 cameraLine;
        *(Vector3i*)((int*)&cameraLine.target_24_) = *(Vector3i const*)(cameraData + 4);
        *(Vector3i*)((int*)&cameraLine.eye_18_) = *(Vector3i const*)(cameraData + 1);
        Vector3fix_Subtract(&cameraLine.eye_18_, &cameraLine.target_24_, &cameraLine.targetToEye_c_);
        unsigned char axis = command->unknown_a_;
        if (axis != 0 && axis < 4) {
            unsigned char axisIndex = axis - 1;
            cameraLine.offset_0_.x = command->unknown_14_.x;
            cameraLine.offset_0_.y = command->unknown_14_.y;
            cameraLine.offset_0_.z = command->unknown_14_.z;
            fix32_t* offsetComponents = (fix32_t*)&cameraLine.offset_0_;
            offsetComponents[axisIndex] = inline_02061c04_5(offsetComponents[axisIndex], -0x1000);
            Vector3fix_Normalize(&cameraLine.targetToEye_c_, &cameraLine.targetToEye_c_);
            Vector3fixMultiplyScalar(&cameraLine.targetToEye_c_, offsetComponents[axisIndex], &cameraLine.targetToEye_c_);
            position.x = cameraLine.eye_18_.x + cameraLine.targetToEye_c_.x;
            position.y = cameraLine.eye_18_.y + cameraLine.targetToEye_c_.y;
            position.z = cameraLine.eye_18_.z + cameraLine.targetToEye_c_.z;
        } else {
            position.x = cameraLine.target_24_.x + inline_02061c04_5(cameraLine.targetToEye_c_.x, command->unknown_14_.x);
            position.y = cameraLine.target_24_.y + inline_02061c04_5(cameraLine.targetToEye_c_.y, command->unknown_14_.y);
            position.z = cameraLine.target_24_.z + inline_02061c04_5(cameraLine.targetToEye_c_.z, command->unknown_14_.z);
        }
        break;
    }
    case 9:
        *(Vector3i*)((int*)&position) = *(Vector3i const*)((int*)&command->unknown_14_);
        if (command->isFacingReversed_20_) yaw = 0x3244;
        break;
    }

    if (side != 0) {
        position.y = 0;
        position.x = 0;
        switch (side) {
        case 1:
            yaw = 0x3244;
            position.z = 0x2800;
            break;
        case 2:
            yaw = 0;
            position.z = -0x2800;
            break;
        }
    }
    for (i = 0, objectIndex = objectIndices; i < objectCount; i++, objectIndex++) {
        GameObject* object = gameState->GetGameObjectByIndex(*objectIndex);
        if (object) {
            *(Vector3i*)(&object->obj3D_.position_.x) = *(Vector3i const*)((int*)&position);
            if (((Struct_ov025_021e514c_3*)object)->flags_0_ & 2) {
                SetFacingInstantly_02033874((struct Struct_02033834*)object, yaw);
            } else {
                SetObject3DRotation_0203db34((unsigned char*)object, 0, yaw, 0);
            }
        }
    }
    return 1;
}
