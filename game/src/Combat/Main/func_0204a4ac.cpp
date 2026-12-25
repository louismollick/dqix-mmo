#include <globaldefs.h>
#include "Graphics/Model3D.h"
#include "World/Object3D.h"

struct Struct_0204a4ac_3;

struct Struct_0204a4ac {
    char unknown_0_[0x8];
    struct Struct_0204a4ac_3* pModel_8_;
};

struct Struct_02107870 {
    unsigned short boneIndex_0_;
    char unknown_2_[0x36];
};

struct Struct_0204a4ac_2 {
    char unknown_0_[0x21c];
    struct Struct_0204a4ac* pTrackedObject_21c_;
    char unknown_220_[0x4];
    char eyeBoneName_224_[0x10];
    char targetBoneName_234_[0x10];
    char followerBoneName_244_[0x10];
    int eyeBoneIndex_254_;
    int targetBoneIndex_258_;
    int followerBoneIndex_25c_;
};

extern struct Struct_02107870 gCameraTrackedBoneMatrices_02107870[3];
extern struct Struct_02107870 data_021078a8;
extern struct Struct_02107870 data_021078e0;

// USA: UpdateBoneCameraTracking_0204a4ac
extern "C" ARM void UpdateBoneCameraTracking_0204a4ac(struct Struct_0204a4ac_2* camera) {
    struct Struct_0204a4ac_3* model;

    if (camera->pTrackedObject_21c_ == NULL || (model = camera->pTrackedObject_21c_->pModel_8_) == NULL) return;

    if (camera->targetBoneIndex_258_ >= 0) ((Object3D*)camera->pTrackedObject_21c_)->UntrackBoneByIndex(camera->eyeBoneIndex_254_);
    if (camera->targetBoneIndex_258_ >= 0) ((Object3D*)camera->pTrackedObject_21c_)->UntrackBoneByIndex(camera->targetBoneIndex_258_);
    if (camera->followerBoneIndex_25c_ >= 0) ((Object3D*)camera->pTrackedObject_21c_)->UntrackBoneByIndex(camera->followerBoneIndex_25c_);

    if (camera->eyeBoneIndex_254_ == -1) camera->eyeBoneIndex_254_ = ((Model3D*)model)->GetBoneIndex(camera->eyeBoneName_224_);
    if (camera->targetBoneIndex_258_ == -1) camera->targetBoneIndex_258_ = ((Model3D*)model)->GetBoneIndex(camera->targetBoneName_234_);
    if (camera->followerBoneIndex_25c_ == -1) camera->followerBoneIndex_25c_ = ((Model3D*)model)->GetBoneIndex(camera->followerBoneName_244_);

    if (camera->targetBoneIndex_258_ >= 0) {
        gCameraTrackedBoneMatrices_02107870[0].boneIndex_0_ = camera->eyeBoneIndex_254_;
        ((Object3D*)camera->pTrackedObject_21c_)->TrackBone((Object3D::TrackedBoneMatrix*)&gCameraTrackedBoneMatrices_02107870[0]);
    }
    if (camera->targetBoneIndex_258_ >= 0) {
        gCameraTrackedBoneMatrices_02107870[1].boneIndex_0_ = camera->targetBoneIndex_258_;
        ((Object3D*)camera->pTrackedObject_21c_)->TrackBone((Object3D::TrackedBoneMatrix*)&data_021078a8);
    }
    if (camera->followerBoneIndex_25c_ >= 0) {
        gCameraTrackedBoneMatrices_02107870[2].boneIndex_0_ = camera->followerBoneIndex_25c_;
        ((Object3D*)camera->pTrackedObject_21c_)->TrackBone((Object3D::TrackedBoneMatrix*)&data_021078e0);
    }
}
