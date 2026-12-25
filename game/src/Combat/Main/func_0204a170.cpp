#include <globaldefs.h>
#include "NitroSDK/Matrix.h"
#include "Graphics/Vector.h"
#include "GameState/GameState.h"

extern "C" void UpdateKeyControlledCamera_020a2d14(void* camera);
extern "C" void UpdateBoneCameraTracking_0204a4ac(void* camera);
extern "C" void SetCameraOrbitFromEye_0202eab8(void* camera);
int fix32ReduceAngle0To2Pi(int angle);

struct Struct_0204a170;
extern "C" int GetKeyControlledCameraMode_020a3570(struct Struct_0204a170* camera);

struct Struct_02033834;
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);

extern Matrix4x3 data_02107874;
extern Matrix4x3 data_021078ac;
extern Matrix4x3 data_021078e4;

struct Struct_0204a170_2 {
    char unknown_0_[0x44];
    Vector3fix position_44_;
    Vector3fix rotation_50_;
};

struct Struct_0204a170_3 {
    char unknown_0_[0x4];
    Vector3fix eye_4_;
    Vector3fix target_10_;
    char unknown_1c_[0x21c - 0x1c];
    struct Struct_0204a170_2* pTrackedObject_21c_;
    struct Struct_0204a170_2* pFollowerObject_220_;
    char unknown_224_[0x260 - 0x224];
    int anchorObjectIndex_260_;
    unsigned char followerTurnCounter_264_;
    unsigned char isFollowerTurnOff_265_;
};

// USA: UpdateBoneCamera_0204a170
extern "C" ARM void UpdateBoneCamera_0204a170(struct Struct_0204a170_3* camera) {
    Matrix4x3 eyeBoneMatrix;
    Matrix4x3 targetBoneMatrix;
    Matrix4x3 followerBoneMatrix;

    if (camera->pTrackedObject_21c_ == NULL) return;

    if (camera->anchorObjectIndex_260_ >= 0) {
        GameState* gameState = GameState::GetInstance();
        void* anchorObject = gameState->GetGameObjectByIndex(camera->anchorObjectIndex_260_);
        if (anchorObject != NULL) {
            *(Vector3i*)((int*)&camera->pTrackedObject_21c_->position_44_) = *(Vector3i const*)((int*)((char*)anchorObject + 0x44));
            *(Vector3i*)((int*)&camera->pTrackedObject_21c_->rotation_50_) = *(Vector3i const*)((int*)((char*)anchorObject + 0x50));
            ((Object3D*)camera->pTrackedObject_21c_)->SetScale(&((Object3D*)anchorObject)->GetScale());
        }
    }

    UpdateKeyControlledCamera_020a2d14(camera);
    if (GetKeyControlledCameraMode_020a3570((struct Struct_0204a170*)camera) != 0) return;
    UpdateBoneCameraTracking_0204a4ac(camera);

    const Vector3fix& objectScale = ((Object3D*)camera->pTrackedObject_21c_)->GetScale();
    ((Object3D*)camera->pTrackedObject_21c_)->MaybeUpdateBonePositions();

    eyeBoneMatrix = data_02107874;
    targetBoneMatrix = data_021078ac;
    followerBoneMatrix = data_021078e4;

    Vector3fix eyePosition;
    Vector3fix targetPosition;
    Vector3fix followerPosition;

    eyePosition.x = eyeBoneMatrix.translation.x; eyePosition.y = eyeBoneMatrix.translation.y; eyePosition.z = eyeBoneMatrix.translation.z;
    targetPosition.x = targetBoneMatrix.translation.x; targetPosition.y = targetBoneMatrix.translation.y; targetPosition.z = targetBoneMatrix.translation.z;
    followerPosition.x = followerBoneMatrix.translation.x; followerPosition.y = followerBoneMatrix.translation.y; followerPosition.z = followerBoneMatrix.translation.z;

    Vector3fixMultiply(&eyePosition, &objectScale, &eyePosition);
    Vector3fixMultiply(&targetPosition, &objectScale, &targetPosition);
    Vector3fixMultiply(&followerPosition, &objectScale, &followerPosition);

    Struct_0204a170_2* trackedObject = camera->pTrackedObject_21c_;
    Vector3fix_Add(&eyePosition, &trackedObject->position_44_, &eyePosition);
    Vector3fix_Add(&targetPosition, &trackedObject->position_44_, &targetPosition);
    Vector3fix_Add(&followerPosition, &trackedObject->position_44_, &followerPosition);

    *(Vector3i*)((int*)&camera->target_10_) = *(Vector3i const*)((int*)&targetPosition);
    *(Vector3i*)((int*)&camera->eye_4_) = *(Vector3i const*)((int*)&eyePosition);
    SetCameraOrbitFromEye_0202eab8(camera);

struct Struct_0204a170_2* followerObject = camera->pFollowerObject_220_;
    if (followerObject == NULL) return;

    int movementAngle = fix32ReduceAngle0To2Pi(fix32_Atan2(followerPosition.x - followerObject->position_44_.x,
                                                        followerPosition.z - followerObject->position_44_.z));
    struct Struct_0204a170_2* movedFollower = camera->pFollowerObject_220_;
    *(Vector3i*)((int*)&movedFollower->position_44_) = *(Vector3i const*)((int*)&followerPosition);

    if (camera->isFollowerTurnOff_265_ != 0) return;

    camera->followerTurnCounter_264_++;
    if (camera->followerTurnCounter_264_ >= 3) {
        SetFacingInstantly_02033874((struct Struct_02033834*)movedFollower,
            FIX32_MULTIPLY(followerObject->rotation_50_.y + movementAngle, 0x800));
        camera->followerTurnCounter_264_ = 0;
    } else {
        SetFacingInstantly_02033874((struct Struct_02033834*)movedFollower, followerObject->rotation_50_.y);
    }
}
