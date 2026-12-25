#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

struct Struct_ov025_021e41a0_4 {
    unsigned char unknown_0_[8];
    const char* pAnimationName_8_;
    unsigned char animationFlags_c_;
    signed char slotIndex_d_;
    unsigned short effectId_e_;
    unsigned char placementFlags_10_;
    unsigned char unknown_11_;
    short offsetX_12_;
    short offsetY_14_;
    short offsetZ_16_;
    short progressThreshold_18_;
    unsigned char unknown_1a_;
};
struct EffectParams_02078398_2 {
    char unknown_0_[0x10];
    unsigned char animationFlags_10_;
    unsigned char isFixedView_11_0_ : 1;
    unsigned char isViewRelative_11_1_ : 1;
    unsigned char isClipped_11_2_ : 1;
    unsigned char unknown_11_3_ : 5;
    short startDelay_12_;
    short parentObjectIndex_14_;
    short parentBoneIndex_16_;
    short lifetime_18_;
    short soundEffectIndex_1a_;
    short soundEffectTime_1c_;
    short unknown_1e_;
    Vector3i unknown_20_;
    Vector3i unknown_2c_;
    Vector3i unknown_38_;
    Vector3i unknown_44_;
};
struct BattleAction_ov000_0215440c_2;
struct Struct_ov025_021e41a0_2 { unsigned char unknown_0_[0x20]; unsigned short unknown_20_; };
struct Struct_ov025_021e41a0_3 { unsigned char unknown_0_[0xe]; short unknown_e_; };
struct BattleAction_ov000_0215440c { unsigned char unknown_0_[9]; unsigned char targetCount_9_; };
#if defined(jpn)
struct Struct_ov025_021e41a0 { unsigned char unknown_0_[0x70f2]; unsigned short unknown_6f02_; };
#else
struct Struct_ov025_021e41a0 { unsigned char unknown_0_[0x6f02]; unsigned short unknown_6f02_; };
#endif
#if defined(jpn)
struct Struct_ov025_021ef988_10 { unsigned char unknown_0_[4]; char* unknown_c_; };
#else
struct Struct_ov025_021ef988_10 { unsigned char unknown_0_[0xc]; char* unknown_c_; };
#endif
extern Struct_ov025_021ef988_10 data_ov025_021ef988;
extern "C" void* GetEffectManager_02057924();
extern "C" Struct_ov025_021e41a0_2* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
extern "C" Struct_ov025_021e41a0_3* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);
extern "C" void InitEffectParams_02078484(EffectParams_02078398_2*);
extern "C" Struct_ov025_021e41a0* GetBattleScene_ov000_02160130();
extern "C" void* PlayEffect_02057fb4(void*, int, void*);
extern "C" void** GetEffectObjectSlot_ov025_021e8cf0(char*, int);

static inline void inline_ov025_021e41a0(Vector3i* arg0, int arg1) {
    arg0->x *= arg1;
    arg0->z *= arg1;
}

// USA: RunBACTPlayEffectCommand_ov025_021e41a0
extern "C" ARM int RunBACTPlayEffectCommand_ov025_021e41a0(Struct_ov025_021e41a0_4* command, BattleAction_ov000_0215440c* action) {
    GameState* var0 = GameState::GetInstance();
    void* var1 = GetEffectManager_02057924();
    Struct_ov025_021e41a0_2* var2 = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
    if (!var2) return 0;
    int var3 = var2->unknown_20_;
    GameObject* var4 = var0->GetGameObjectByIndex(var3);
    int var5 = var4->obj3D_.normalizedAnimationTime_;
    if (command->progressThreshold_18_ > 0 && var5 < command->progressThreshold_18_) return 0;
    EffectParams_02078398_2 var6;
    InitEffectParams_02078484(&var6);
    var6.isClipped_11_2_ = 0;
    int var7 = 1;
    if (command->placementFlags_10_ & 1) {
        Vector3i var8 = {};
        for (int var9 = 0; var9 < action->targetCount_9_; var9++) {
            Struct_ov025_021e41a0_3* var10 = GetActionTarget_ov000_021600f8(action, var9);
            if (var10) {
                GameObject* var11 = var0->GetGameObjectByIndex(var10->unknown_e_);
                if (var11) {
                    Vector3i var12 = var11->obj3D_.position_;
                    Vector3fix_Add(&var8, &var12, &var8);
                    var6.unknown_44_ = var11->obj3D_.GetScale();
                }
            }
        }
        if (action->targetCount_9_) {
            int var13 = 4096.0f * (1.0f / (unsigned int)action->targetCount_9_);
            Vector3fixMultiplyScalar(&var8, var13, &var8);
        }
        Struct_ov025_021e41a0_3* var14 = GetActionTarget_ov000_021600f8(action, 0);
        Vector3i var15 = {command->offsetX_12_, command->offsetY_14_, command->offsetZ_16_};
        int var16 = 0;
        int var17 = var14->unknown_e_;
        if (var17 >= 0 && var17 <= 3) var16 = 1;
        if (!var16) inline_ov025_021e41a0(&var15, -1);
        Vector3fix_Add(&var8, &var15, &var8);
        var6.unknown_2c_ = var8;
        int var18 = 0;
        int var19 = var14->unknown_e_;
        if (var19 >= 0 && var19 <= 3) var18 = 1;
        var6.unknown_38_.y = var18 ? 0x3244 : 0;
        var7 = 0;
    }
    if (var7) var6.parentObjectIndex_14_ = var3;
    if (command->pAnimationName_8_) strcpy(var6.unknown_0_, command->pAnimationName_8_);
    var6.animationFlags_10_ = command->animationFlags_c_;
    var6.isFixedView_11_0_ = command->unknown_1a_;
    if (var6.isFixedView_11_0_) {
        var6.parentObjectIndex_14_ = -1;
        var6.unknown_44_.x = 0x800;
        var6.unknown_44_.y = 0x800;
        var6.unknown_44_.z = 0x800;
    }
    Struct_ov025_021e41a0* var20 = GetBattleScene_ov000_02160130();
    var20->unknown_6f02_ = command->effectId_e_;
    void* var21 = PlayEffect_02057fb4(var1, command->effectId_e_, &var6);
    void** var22 = GetEffectObjectSlot_ov025_021e8cf0(data_ov025_021ef988.unknown_c_, command->slotIndex_d_);
    if (var22) *var22 = var21;
    return 1;
}
