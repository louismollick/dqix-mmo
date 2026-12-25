#include <globaldefs.h>
#include "World/Object3D.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" void* GetEffectManager_02057924(void);
extern "C" void __clear(void* arg0, int arg1);

struct Struct_02037d88_9;

struct EffectParams_02078398_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[0xf];
    unsigned char animationFlags_10_;
    unsigned char isFixedView_11_0_ : 1;
    unsigned char isViewRelative_11_1_ : 1;
    unsigned char isClipped_11_2_ : 1;
    unsigned char unknown_11_3_ : 1;
    unsigned char isLifetimeOverridden_11_4_ : 1;
    unsigned char isKeptAlive_11_5_ : 1;
    unsigned char isWrappedWithShip_11_6_ : 1;
    unsigned char isWrappedWithStarflight_11_7_ : 1;
    short startDelay_12_;
    short parentObjectIndex_14_;
    short parentBoneIndex_16_;
    short lifetime_18_;
    short soundEffectIndex_1a_;
    short soundEffectTime_1c_;
    short unknown_1e_;
    int unknown_20_; int velocityY_24_; int velocityZ_28_; int unknown_2c_; int positionY_30_;
    int positionZ_34_; int unknown_38_; int rotationY_3c_; int rotationZ_40_;
    int unknown_44_; int scaleY_48_; int scaleZ_4c_;
};
extern "C" void InitEffectParams_02078484(struct EffectParams_02078398_2* params);

struct Vector3i;

extern "C" void PlayEffect_02057fb4(void* effectManager, int effectId, void* params);

extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);

struct Struct_02039df4;

struct Struct_0207853c { int unknown_0_; int unknown_4_; int unknown_8_; };
extern "C" void SendFieldMonsterState_ov017_021c95ec(int zoneId, int slotIndex, int monsterId, int state, int targetObjectIndex, struct Struct_0207853c position, int targetFacing, int hasReachedOrLostTarget, int isStoppedByWall);

struct Struct_0207853c_2 {
    char unknown_0_[0x2];
    short monsterId_2_;
    short objectIndex_4_;
    unsigned short unknown_6_;
    char unknown_8_[0x3c];
    int unknown_44_; int unknown_48_; int unknown_4c_;
    char unknown_50_[0x62];
    short moveSpeed_b2_;
    char unknown_b4_[0xc4];
    short fadeOutEffectId_178_;
};

// USA: EnterFieldMonsterFadeOutState_0207853c
extern "C" ARM int EnterFieldMonsterFadeOutState_0207853c(struct Struct_0207853c_2* monster) {
    void* wireless = func_0202ae18();
    monster->moveSpeed_b2_ = 0;
    ((Object3D*)((struct Struct_02037d88_9*)monster))->TransitionInheritedAlpha(0, 0x7d);

    if (monster->fadeOutEffectId_178_ > 0) {
        void* effectManager = GetEffectManager_02057924();
        struct EffectParams_02078398_2 effectParams;
        InitEffectParams_02078484(&effectParams);
        *(Vector3i*)&effectParams.unknown_2c_ = *(Vector3i const*)&monster->unknown_44_;
        const Vector3fix& scale = ((Object3D*)monster)->GetScale();
        *(Vector3i*)&effectParams.unknown_44_ = *(Vector3i const*)((int*)&scale);
        PlayEffect_02057fb4(effectManager, monster->fadeOutEffectId_178_, &effectParams);
    }

    if (IsLocalWirelessOn_0202b7d8((int*)wireless) && GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) == 0) {
        int zoneId = ((Object3D*)((struct Struct_02039df4*)monster))->GetField06();
        int monsterId = monster->monsterId_2_;
        int slotIndex = (monster->objectIndex_4_ - 0x70) % 0xc;
        if (slotIndex >= 0 && slotIndex < 0xc) {
            struct Struct_0207853c zeroPosition;
            __clear(&zeroPosition, 0xc);
            SendFieldMonsterState_ov017_021c95ec(zoneId, slotIndex, monsterId, 0xb, -1, zeroPosition, 0, 0, 0);
        }
    }

    return 1;
}
