#include <globaldefs.h>
#include "World/Object3D.h"
#include "Memory/SafeAllocator.h"

struct Struct_0205563c {
    int unknown_0_;
    int pEffectInstance_4_;
    int pObject_8_;
    int pBeffResource_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
};
struct Struct_020d6f9c_5 { unsigned char unknown_0_[0xe8]; Matrix4x3 transform_e8_; };
struct Struct_02055660 { void* unknown_0_; void* pEffectInstance_4_; int unknown_8_; int unknown_c_; };

extern "C" void ResetEffectSlot_02059cc8(unsigned char* slot);
extern "C" void InitBeffEffect_0205563c(Struct_0205563c* beffEffect);
extern "C" int func_02055660(Struct_02055660* arg0, int arg1, int arg2, int arg3);
extern const Vector3fix gCombatantEffectModelScale_020ee20c;
extern const Vector3fix gCombatantEffectSharedModelScale_020ee200;

struct Struct_020d6f9c_6 {
    unsigned char isFixedView_0_0_ : 1;
    unsigned char unknown_0_1_ : 1;
    unsigned char isClipped_0_2_ : 1;
    unsigned char unknown_0_3_ : 1;
    unsigned char unknown_0_4_ : 1;
    unsigned char unknown_0_5_ : 1;
    unsigned char isWrappedWithShip_0_6_ : 1;
    unsigned char isWrappedWithStarflight_0_7_ : 1;
};

struct Struct_020d6f9c_7 {
    char animName_0_[16];
    unsigned char animationFlags_10_;
    Struct_020d6f9c_6 flags_11_;
    short startDelay_12_;
    short parentObjectIndex_14_;
    short parentBoneIndex_16_;
    short lifetime_18_;
    short soundEffectIndex_1a_;
    short soundEffectTime_1c_;
    Vector3fix velocity_20_;
    Vector3fix position_2c_;
    Vector3fix rotation_38_;
    Vector3fix scale_44_;

};

union Struct_020d6f9c {
    Object3D object_0_;
    Struct_0205563c beffEffectWords_0_;
    Struct_02055660 beffEffect_0_;
};

struct Struct_020d6f9c_2 {
    Struct_020d6f9c drawnEffect_0_;
    int hasBeffFile_ac_;
    short startDelay_b0_;
    short parentObjectIndex_b2_;
    short parentBoneIndex_b4_;
    short lifetime_b6_;
    int soundEffectIndex_b8_;
    int soundEffectTime_bc_;
    Vector3fix velocity_c0_;
    Struct_020d6f9c_6 flags_cc_;
    unsigned char unknown_cd_[3];
    int effectId_d0_;
    int unknown_d4_;
};

struct Struct_020d6f9c_3 {
    int id_0_;
    unsigned char unknown_4_[0x10];
    Object3D object_14_;
    unsigned char beffResource_c0_[0x128];
    int hasBeffFile_1e8_;
    Struct_020d6f9c_3* pNext_1ec_;
};

struct Struct_020d6f9c_4 {
    Struct_020d6f9c_2 slots_0_[12];
    Struct_020d6f9c_3* pEffects_a20_;
    unsigned short usedMask_a24_;
    unsigned short visibleMask_a26_;
    SafeAllocator allocator_a28_;
};

// USA: SetCombatantStatusEffect_020d6f9c
extern "C" ARM void SetCombatantStatusEffect_020d6f9c(void* combatantSlots, int combatantIndex, int effectId) {
    Struct_020d6f9c_3* effect;
    Struct_020d6f9c_4* combatantSlotsView = (Struct_020d6f9c_4*)combatantSlots;
    if (combatantSlotsView->allocator_a28_.GetMaxPossibleAllocation() < 0x7e4) return;
    if (combatantIndex >= 0xc0) combatantIndex -= 0xbc;
    if (combatantSlotsView->usedMask_a24_ & (1 << combatantIndex)) {
        if (combatantSlotsView->slots_0_[combatantIndex].effectId_d0_ == effectId) return;
        ResetEffectSlot_02059cc8((unsigned char*)&combatantSlotsView->slots_0_[combatantIndex]);
        combatantSlotsView->slots_0_[combatantIndex].unknown_d4_ = 0;
    }
    Struct_020d6f9c_7 params;
    params.animName_0_[0] = 0;
    params.animationFlags_10_ = 1;
    params.startDelay_12_ = 0;
    params.parentObjectIndex_14_ = -1;
    params.parentBoneIndex_16_ = -1;
    params.lifetime_18_ = -1;
    params.soundEffectIndex_1a_ = -1;
    params.soundEffectTime_1c_ = -0x1000;
    params.velocity_20_.x = 0;
    params.velocity_20_.y = 0;
    params.velocity_20_.z = 0;
    params.position_2c_.x = 0;
    params.position_2c_.y = 0;
    params.position_2c_.z = 0;
    params.rotation_38_.x = 0;
    params.rotation_38_.y = 0;
    params.rotation_38_.z = 0;
    params.scale_44_.x = 0x1000;
    params.scale_44_.y = 0x1000;
    params.scale_44_.z = 0x1000;
    params.flags_11_.isFixedView_0_0_ = 0;
    params.flags_11_.unknown_0_1_ = 0;
    params.flags_11_.isClipped_0_2_ = 1;
    params.flags_11_.unknown_0_3_ = 0;
    params.flags_11_.unknown_0_4_ = 0;
    params.flags_11_.unknown_0_5_ = 0;
    params.flags_11_.isWrappedWithShip_0_6_ = 0;
    params.flags_11_.isWrappedWithStarflight_0_7_ = 0;
    params.animationFlags_10_ = 0;
    Vector3fix modelScale = gCombatantEffectModelScale_020ee20c;
    params.scale_44_ = modelScale;
    combatantSlotsView->usedMask_a24_ |= 1 << combatantIndex;
    combatantSlotsView->visibleMask_a26_ |= 1 << combatantIndex;
    effect = combatantSlotsView->pEffects_a20_;
    while (effect != NULL) {
        if (effectId == effect->id_0_) break;
        effect = effect->pNext_1ec_;
    }
    if (effect == NULL) return;
    if (effect->hasBeffFile_1e8_ == 0) {
        Struct_020d6f9c_2* slot = &combatantSlotsView->slots_0_[combatantIndex];
        slot->drawnEffect_0_.object_0_.Initialize();
        slot->drawnEffect_0_.object_0_.SetFlag16();
        slot->effectId_d0_ = effect->id_0_;
        slot->hasBeffFile_ac_ = effect->hasBeffFile_1e8_;
        effect->object_14_.ShallowCloneTo(&slot->drawnEffect_0_.object_0_);
        slot->drawnEffect_0_.object_0_.position_ = params.position_2c_;
        slot->drawnEffect_0_.object_0_.SetScale(&params.scale_44_);
        int rotationY = params.rotation_38_.y;
        int rotationX = params.rotation_38_.x;
        slot->drawnEffect_0_.object_0_.rotation_.x = rotationX;
        slot->drawnEffect_0_.object_0_.rotation_.y = rotationY;
        slot->drawnEffect_0_.object_0_.rotation_.z = 0x3244;
        if (params.animName_0_[0] == 0) {
            slot->drawnEffect_0_.object_0_.MaybeSetBCFGAnimation(0, params.animationFlags_10_);
        } else {
            slot->drawnEffect_0_.object_0_.MaybeSetRegularAnimation(params.animName_0_, params.animationFlags_10_);
        }
        slot->startDelay_b0_ = params.startDelay_12_;
        slot->parentObjectIndex_b2_ = params.parentObjectIndex_14_;
        slot->parentBoneIndex_b4_ = params.parentBoneIndex_16_;
        slot->lifetime_b6_ = params.lifetime_18_;
        slot->soundEffectIndex_b8_ = params.soundEffectIndex_1a_;
        slot->soundEffectTime_bc_ = params.soundEffectTime_1c_;
        slot->velocity_c0_ = params.velocity_20_;
        slot->flags_cc_.unknown_0_1_ = params.flags_11_.isFixedView_0_0_ != 0;
    } else {
        combatantSlotsView->slots_0_[combatantIndex].effectId_d0_ = effect->id_0_;
        combatantSlotsView->slots_0_[combatantIndex].hasBeffFile_ac_ = effect->hasBeffFile_1e8_;
        combatantSlotsView->slots_0_[combatantIndex].startDelay_b0_ = params.startDelay_12_;
        combatantSlotsView->slots_0_[combatantIndex].parentObjectIndex_b2_ = params.parentObjectIndex_14_;
        combatantSlotsView->slots_0_[combatantIndex].parentBoneIndex_b4_ = params.parentBoneIndex_16_;
        combatantSlotsView->slots_0_[combatantIndex].lifetime_b6_ = params.lifetime_18_;
        combatantSlotsView->slots_0_[combatantIndex].soundEffectIndex_b8_ = params.soundEffectIndex_1a_;
        combatantSlotsView->slots_0_[combatantIndex].soundEffectTime_bc_ = params.soundEffectTime_1c_;
        combatantSlotsView->slots_0_[combatantIndex].velocity_c0_ = params.velocity_20_;
        combatantSlotsView->slots_0_[combatantIndex].flags_cc_.unknown_0_1_ = params.flags_11_.isFixedView_0_0_ != 0;
        InitBeffEffect_0205563c(&combatantSlotsView->slots_0_[combatantIndex].drawnEffect_0_.beffEffectWords_0_);
        func_02055660(&combatantSlotsView->slots_0_[combatantIndex].drawnEffect_0_.beffEffect_0_, (int)&effect->beffResource_c0_, (int)&effect->object_14_, (int)&combatantSlotsView->allocator_a28_);
        Matrix4x3 startTransform;
        Mat4x3_WriteIdentity(&startTransform);
        Mat4x3_ApplyTranslation(&startTransform, &startTransform, params.position_2c_.x, params.position_2c_.y, params.position_2c_.z);
        Struct_020d6f9c_5* effectInstance = (Struct_020d6f9c_5*)combatantSlotsView->slots_0_[combatantIndex].drawnEffect_0_.beffEffect_0_.pEffectInstance_4_;
        effectInstance->transform_e8_ = startTransform;
        Vector3fix sharedModelScale = gCombatantEffectSharedModelScale_020ee200;
        effect->object_14_.SetScale(&sharedModelScale);
    }
}
