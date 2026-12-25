#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov009_0218aa28 { int unknown_0_; int unknown_4_; int unknown_8_; };

struct Struct_ov001_021592bc { int unknown_0_; int unknown_4_; int unknown_8_; };
struct Vector3i;
void Vector3fixMultiplyScalar(Vector3i const*, int, Vector3i*);

struct Struct_02059cfc_2;
struct Struct_02059cfc_3;
extern "C" void SetObject3DPositionFromVector_02059f38(struct Struct_02059cfc_2* object, struct Struct_02059cfc_3* position);

struct Struct_02059cfc_4;

extern "C" void ResetEffectSlot_02059cc8(unsigned char* slot);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);

struct Struct_02057334_2;
extern "C" int HasBeffEmitterFinished_02057854(struct Struct_02057334_2* emitter);

extern "C" int UpdateEffectParticles_02055774(int* effect);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

struct Struct_0200ffc0;
extern "C" unsigned char* GetShip_0200ffc0(Struct_0200ffc0*);
struct Struct_0200ffd0;
extern "C" unsigned char* GetStarflight_0200ffd0(Struct_0200ffd0*);

extern int gSoundEffectManager_02108760;

struct Struct_02059cfc_5 {
    unsigned char unknown_0_0_:1;
    unsigned char unknown_0_1_:1;
    unsigned char unknown_0_2_:1;
    unsigned char unknown_0_3_:1;
    unsigned char unknown_0_4_:1;
    unsigned char unknown_0_5_:1;
    unsigned char unknown_0_6_:1;
    unsigned char unknown_0_7_:1;
};

struct Struct_02059cfc {
    char unknown_0_[0x4];
    struct Struct_02057334_2* pEffectInstance_4_;
    char unknown_8_[0x11];
    unsigned char animationFlags_19_;
    char unknown_1a_[0xa];
    int normalizedAnimationTime_24_;
    int prevFrameNormalizedAnimationTime_28_;
    char unknown_2c_[0x18];
    struct Struct_ov009_0218aa28 position_44_;
    char unknown_50_[0x5c];
    int unknown_ac_;
    short unknown_b0_;
    char unknown_b2_[0x4];
    short unknown_b6_;
    int soundEffectIndex_b8_;
    int soundEffectTime_bc_;
    struct Struct_ov009_0218aa28 velocity_c0_;
    struct Struct_02059cfc_5 flags_cc_;
};

// USA: func_02059cfc
extern "C" ARM void func_02059cfc(unsigned char* arg0, int arg1, int arg2) {
    struct Struct_02059cfc* var0 = (struct Struct_02059cfc*)arg0;
    GameState* var1 = GameState::GetInstance();

    if (var0->unknown_b0_ > 0) {
        var0->unknown_b0_ -= arg1;
        return;
    }

    if (var0->unknown_ac_ == 0) {
        if (var1->GetGameObjectByIndex(arg2) == 0) {
            return;
        }

        if (var0->soundEffectIndex_b8_ > 0) {
            int var2 = var0->prevFrameNormalizedAnimationTime_28_;
            int var3 = var0->soundEffectTime_bc_;
            if (var2 <= var3) {
                int var4 = var0->normalizedAnimationTime_24_;
                if (var3 < var4) {
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, var0->soundEffectIndex_b8_, 0);
                }
            }
        }

        struct Struct_ov009_0218aa28 var5 = var0->position_44_;

        int var6 = 0;
        if (var0->flags_cc_.unknown_0_4_) {
            unsigned char* var7 = GetShip_0200ffc0((Struct_0200ffc0*)var1);
            if (var7 != 0) {
                var6 = *(int*)(var7 + 0x130);
            }
        } else if (var0->flags_cc_.unknown_0_5_) {
            unsigned char* var8 = GetStarflight_0200ffd0((Struct_0200ffd0*)var1);
            if (var8 != 0) {
                var6 = *(int*)(var8 + 0x130);
            }
        }

        if (var0->flags_cc_.unknown_0_4_ || var0->flags_cc_.unknown_0_5_) {
            if ((var6 & 1) && var5.unknown_0_ > 0) {
                var5.unknown_0_ -= 0x120000;
            } else if ((var6 & 2) && var5.unknown_0_ < 0) {
                var5.unknown_0_ += 0x120000;
            }
            if ((var6 & 4) && var5.unknown_8_ > 0) {
                var5.unknown_8_ -= 0xe0000;
            } else if ((var6 & 8) && var5.unknown_8_ < 0) {
                var5.unknown_8_ += 0xe0000;
            }
        }

        struct Struct_ov009_0218aa28 var9;
        Vector3fixMultiplyScalar((Vector3i const*)&var0->velocity_c0_, arg1 << 12, (Vector3i*)&var9);
        Vector3fix_Add((const Vector3fix*)&var5, (const Vector3fix*)&var9, (Vector3fix*)&var5);
        SetObject3DPositionFromVector_02059f38((struct Struct_02059cfc_2*)var0, (struct Struct_02059cfc_3*)&var5);

        ((Object3D*)var0)->AdvanceEffects();

        if (var0->animationFlags_19_ & 1) {
            if (((Object3D*)((struct Struct_02059cfc_4*)var0))->HasAnimationStopped()) {
                ClearGameObjectByIndex_0200fd48(var1, arg2);
                ResetEffectSlot_02059cc8(arg0);
            }
        }

        if (var0->unknown_b6_ > 0) {
            var0->unknown_b6_ -= arg1;
            if (var0->unknown_b6_ <= 0) {
                ClearGameObjectByIndex_0200fd48(var1, arg2);
                ResetEffectSlot_02059cc8(arg0);
            }
        }
    } else {
        if (var1->GetGameObjectByIndex(arg2) == 0) {
            return;
        }
        if (HasBeffEmitterFinished_02057854(var0->pEffectInstance_4_) == 1) {
            ClearGameObjectByIndex_0200fd48(var1, arg2);
            ResetEffectSlot_02059cc8(arg0);
        } else {
            UpdateEffectParticles_02055774((int*)arg0);
        }
    }
}
