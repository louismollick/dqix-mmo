#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Graphics3D/Animation.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

struct Struct_0205563c { int unknown_0_[7]; };
struct Struct_02057fd8_4 {
    unsigned char unknown_0_[8];
    int lifetime_8_;
    unsigned char isLooped_c_;
    unsigned char unknown_d_[0x2c];
    unsigned char isKeptAfterEnd_39_, isWrappedWithShip_3a_, isWrappedWithStarflight_3b_;
    unsigned char unknown_3c_[0xac];
    Matrix4x3 transform_e8_;
};
struct Struct_02055660 { void* unknown_0_; Struct_02057fd8_4* pEffectInstance_4_; int unknown_8_, unknown_c_; };
struct Struct_02057fd8_5 {
    unsigned char isFixedView_0_0_ : 1, unknown_0_1_ : 1, isClipped_0_2_ : 1, unknown_0_3_ : 1;
    unsigned char unknown_0_4_ : 1, unknown_0_5_ : 1, isWrappedWithShip_0_6_ : 1, isWrappedWithStarflight_0_7_ : 1;
};
struct Struct_02057fd8_6 {
    char animName_0_[16];
    unsigned char animationFlags_10_;
    Struct_02057fd8_5 flags_11_;
    short startDelay_12_, parentObjectIndex_14_, parentBoneIndex_16_, lifetime_18_, soundEffectIndex_1a_, soundEffectTime_1c_;
    short unknown_1e_;
    Vector3i velocity_20_, position_2c_, rotation_38_, scale_44_;
};
union Struct_02057fd8_7 { Object3D object_0_; Struct_0205563c beffEffectWords_0_; Struct_02055660 beffEffect_0_; };
struct Struct_02057fd8 {
    Struct_02057fd8_7 drawnEffect_0_;
    int hasBeffFile_ac_;
    short startDelay_b0_, parentObjectIndex_b2_, parentBoneIndex_b4_, lifetime_b6_;
    int soundEffectIndex_b8_, soundEffectTime_bc_;
    Vector3i velocity_c0_;
    Struct_02057fd8_5 flags_cc_;
    unsigned char unknown_cd_[3];
    int effectId_d0_;
};
struct Struct_02057fd8_2 {
    int id_0_, pAllocator_4_;
    unsigned char unknown_8_[0xc];
    Object3D object_14_;
    unsigned char beffResource_c0_[0x128];
    int hasBeffFile_1e8_;
};
struct Struct_02057fd8_3 { unsigned char unknown_0_[8]; Struct_02057fd8 effectSlots_8_[16]; };
extern "C" void InitBeffEffect_0205563c(Struct_0205563c*);
extern "C" int func_02055660(Struct_02055660*, int, int, int);
extern "C" void SetGameObjectByIndex_0200fd38(GameState*, int, GameObject*);
Nitro3DRenderContext* GetModel3DContext(Model3D*);
extern "C" void func_020e2fdc(Nitro3DRenderCommandHandler*);
extern const char gOffsetBoneName_020e7d90[];
extern const Vector3i data_020e7d84;

#define COPY_REACTION_FLAGS_02057FD8() \
    effectManager->effectSlots_8_[i].flags_cc_.unknown_0_1_ = params->flags_11_.isFixedView_0_0_ != 0; \
    effectManager->effectSlots_8_[i].flags_cc_.isClipped_0_2_ = params->flags_11_.isClipped_0_2_ != 0; \
    effectManager->effectSlots_8_[i].flags_cc_.unknown_0_3_ = params->flags_11_.unknown_0_1_ != 0; \
    effectManager->effectSlots_8_[i].flags_cc_.unknown_0_4_ = params->flags_11_.isWrappedWithShip_0_6_ != 0; \
    effectManager->effectSlots_8_[i].flags_cc_.unknown_0_5_ = params->flags_11_.isWrappedWithStarflight_0_7_ != 0

// USA: StartEffectInFreeSlot_02057fd8
extern "C" ARM int StartEffectInFreeSlot_02057fd8(Struct_02057fd8_3* effectManager, Struct_02057fd8_2* effect, Struct_02057fd8_6* params) {
    GameState* gameState = GameState::GetInstance();
    if (!effect) return -1;
    if (!params) return -1;
    int objectIndex = -1;
    int i;
    for (i = 0; i < 16; ++i) {
        if (!gameState->GetGameObjectByIndex(i + 0xd0)) {
            objectIndex = i + 0xd0;
            break;
        }
    }
    if (objectIndex == -1) return -1;
    effectManager->effectSlots_8_[i].hasBeffFile_ac_ = effect->hasBeffFile_1e8_;
    if (effect->hasBeffFile_1e8_ == 0) {
        Object3D* object = &effectManager->effectSlots_8_[i].drawnEffect_0_.object_0_;
        object->Initialize();
        effectManager->effectSlots_8_[i].effectId_d0_ = effect->id_0_;
        effect->object_14_.ShallowCloneTo(object);
        object->position_ = params->position_2c_;
        object->rotation_ = params->rotation_38_;
        object->SetScale(params->scale_44_.x, params->scale_44_.y, params->scale_44_.z);
        if (params->animName_0_[0] == 0) object->MaybeSetBCFGAnimation(0, params->animationFlags_10_);
        else object->MaybeSetRegularAnimation(params->animName_0_, params->animationFlags_10_);
        effectManager->effectSlots_8_[i].startDelay_b0_ = params->startDelay_12_;
        effectManager->effectSlots_8_[i].parentObjectIndex_b2_ = params->parentObjectIndex_14_;
        effectManager->effectSlots_8_[i].parentBoneIndex_b4_ = params->parentBoneIndex_16_;
        effectManager->effectSlots_8_[i].lifetime_b6_ = params->lifetime_18_;
        effectManager->effectSlots_8_[i].soundEffectIndex_b8_ = params->soundEffectIndex_1a_;
        effectManager->effectSlots_8_[i].soundEffectTime_bc_ = params->soundEffectTime_1c_;
        effectManager->effectSlots_8_[i].velocity_c0_ = params->velocity_20_;
        COPY_REACTION_FLAGS_02057FD8();
        SetGameObjectByIndex_0200fd38(gameState, objectIndex, reinterpret_cast<GameObject*>(object));
        if (object->pModel_) {
            Nitro3DRenderContext* renderContext = GetModel3DContext(object->pModel_);
            Nitro3DNameList* boneNameList = renderContext->model ? &renderContext->model->boneList : 0;
            int offsetBoneIndex = boneNameList ? Nitro3D_GetNameListIndex((const Nitro3DNameList*)(boneNameList), (const char*)(gOffsetBoneName_020e7d90)) : -1;
            if (offsetBoneIndex >= 0) {
                Nitro3D_SetRenderHook(renderContext, func_020e2fdc, 0, 7, 1);
            }
        }
    } else {
        effectManager->effectSlots_8_[i].effectId_d0_ = effect->id_0_;
        effectManager->effectSlots_8_[i].startDelay_b0_ = params->startDelay_12_;
        effectManager->effectSlots_8_[i].parentObjectIndex_b2_ = params->parentObjectIndex_14_;
        effectManager->effectSlots_8_[i].parentBoneIndex_b4_ = params->parentBoneIndex_16_;
        effectManager->effectSlots_8_[i].lifetime_b6_ = params->lifetime_18_;
        effectManager->effectSlots_8_[i].soundEffectIndex_b8_ = params->soundEffectIndex_1a_;
        effectManager->effectSlots_8_[i].soundEffectTime_bc_ = params->soundEffectTime_1c_;
        effectManager->effectSlots_8_[i].velocity_c0_ = params->velocity_20_;
        COPY_REACTION_FLAGS_02057FD8();
        SetGameObjectByIndex_0200fd38(gameState, objectIndex, reinterpret_cast<GameObject*>(&effect->object_14_));
        InitBeffEffect_0205563c(&effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffectWords_0_);
        func_02055660(&effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_, reinterpret_cast<int>(effect->beffResource_c0_), reinterpret_cast<int>(&effect->object_14_), effect->pAllocator_4_);
        Matrix4x3 startTransform __attribute__((aligned(4)));
        Mat4x3_WriteIdentity(&startTransform);
        Mat4x3_ApplyTranslation(&startTransform, &startTransform, params->position_2c_.x, params->position_2c_.y, params->position_2c_.z);
        Struct_02057fd8_4* effectInstance = effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_;
        effectInstance->transform_e8_ = startTransform;
        Vector3i sharedModelScale = data_020e7d84;
        effect->object_14_.SetScale(&sharedModelScale);
        if (params->flags_11_.unknown_0_3_ && effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_) effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_->isLooped_c_ = 0;
        if (params->flags_11_.unknown_0_4_ && effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_) effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_->lifetime_8_ = params->lifetime_18_;
        if (params->flags_11_.unknown_0_5_ && effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_) effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_->isKeptAfterEnd_39_ = 1;
        if (params->flags_11_.isWrappedWithShip_0_6_ && effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_) effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_->isWrappedWithShip_3a_ = 1;
        if (params->flags_11_.isWrappedWithStarflight_0_7_ && effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_) effectManager->effectSlots_8_[i].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_->isWrappedWithStarflight_3b_ = 1;
    }
    return objectIndex;
}
