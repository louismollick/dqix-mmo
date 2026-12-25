#include <globaldefs.h>

struct Struct_ov015_0218eef0 {
    unsigned int pScene_0_;
    unsigned int pTextureArenaSlot_4_;
    unsigned int pModelAllocators_8_;
    unsigned int pName_c_;
    unsigned int pMonsterData_10_;
    unsigned int pAnimationBuffer_14_;
    unsigned int animationBufferSize_18_;
    unsigned char modelType_1c_;
    unsigned char unknown_1d_[3];
    unsigned int pItemIds_20_;
    unsigned int pModelObjects_24_;
    unsigned int pEffectInstance_28_;
    unsigned char reloadState_2c_;
    unsigned char unknown_2d_[3];
    unsigned int unknown_30_;
    unsigned short triangleCount_34_;
    unsigned short quadCount_36_;
    short motionEntryIndex_38_;
    unsigned char isPaused_3a_;
    unsigned char gender_3b_;
    unsigned char hairColor_3c_;
    unsigned char eyeColor_3d_;
    unsigned char skinColor_3e_;
    unsigned char unknown_3f_;
    unsigned short heightScale_40_;
    unsigned short widthScale_42_;
    unsigned int animationFlags_44_;
    unsigned int isBattleMotionSet_48_;
    unsigned int savedFrameRate_4c_;
    unsigned char weaponBoneIndex_50_;
    unsigned char unknown_51_[3];
    unsigned int isWeaponInBothHands_54_;
    unsigned int isWeaponInBothHands_58_;
};

// USA: InitViewerModel_ov015_0218eef0
extern "C" ARM void InitViewerModel_ov015_0218eef0(Struct_ov015_0218eef0 *viewerModel) {
    int clearValue = 0;
    int initialValue = 2;
    viewerModel->pTextureArenaSlot_4_ = clearValue;
    viewerModel->pModelAllocators_8_ = clearValue;
    viewerModel->pName_c_ = clearValue;
    viewerModel->pMonsterData_10_ = clearValue;
    viewerModel->pAnimationBuffer_14_ = clearValue;
    viewerModel->animationBufferSize_18_ = clearValue;
    viewerModel->modelType_1c_ = clearValue;
    viewerModel->pItemIds_20_ = clearValue;
    viewerModel->pModelObjects_24_ = clearValue;
    viewerModel->pEffectInstance_28_ = clearValue;
    viewerModel->reloadState_2c_ = initialValue;
    viewerModel->unknown_30_ = clearValue;
    viewerModel->triangleCount_34_ = clearValue;
    viewerModel->quadCount_36_ = clearValue;
    viewerModel->motionEntryIndex_38_ = initialValue - 3;
    viewerModel->isPaused_3a_ = clearValue;
    viewerModel->gender_3b_ = clearValue;
    viewerModel->eyeColor_3d_ = clearValue;
    viewerModel->hairColor_3c_ = clearValue;
    viewerModel->skinColor_3e_ = initialValue;
    viewerModel->heightScale_40_ = 0x1000;
    viewerModel->widthScale_42_ = 0x1000;
    viewerModel->animationFlags_44_ = 0x10;
    viewerModel->isBattleMotionSet_48_ = clearValue;
    viewerModel->savedFrameRate_4c_ = clearValue;
    viewerModel->pScene_0_ = clearValue;
    viewerModel->weaponBoneIndex_50_ = clearValue;
    viewerModel->isWeaponInBothHands_54_ = clearValue;
    viewerModel->isWeaponInBothHands_58_ = clearValue;
}
