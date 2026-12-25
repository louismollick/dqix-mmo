#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "std_library_functions.h"

struct EffectParams_02078398_2 {
    char unknown_0_[0x10];
    unsigned char animationFlags_10_;
    unsigned char unknown_11_;
    short startDelay_12_;
    short parentObjectIndex_14_;
    short parentBoneIndex_16_;
    short lifetime_18_;
    short soundEffectIndex_1a_;
    short soundEffectTime_1c_;
    short unknown_1e_;
    Vector3fix unknown_20_;
    Vector3fix unknown_2c_;
    Vector3fix unknown_38_;
    Vector3fix unknown_44_;
};

struct BattleAction_ov000_0215440c_2;
struct BattleAction_ov000_0215440c;

struct Struct_ov000_0215440c_4 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
};

struct Struct_ov000_0215440c_5 {
    char unknown_0_[0xe];
    short combatantIndex_e_;
};

struct Struct_ov025_021ef9a8 { int unknown_0_; int unknown_4_; int unknown_8_; int unknown_c_; int unknown_10_; int unknown_14_; };

struct Struct_ov025_021ef988_11 {
    char unknown_0_[0x20];
    int commandStep_20_;
    int effectObjectIndex_24_;
};

struct Struct_ov025_021e4624 {
    char unknown_0_[8];
    const char* pAnimationName_8_;
    unsigned short effectId_c_;
    short speed_e_;
};

extern "C" Struct_ov000_0215440c_4* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2* action, int index);
extern "C" Struct_ov000_0215440c_5* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c* action, int index);
extern "C" void ResetBACTCommandState_ov025_021e3158(struct Struct_ov025_021ef9a8* state);
extern "C" void InitEffectParams_02078484(struct EffectParams_02078398_2* params);
extern "C" int PlayEffect_02057fb4(void*, int, void*);
extern "C" void func_02057db8(void*, int);
extern "C" void* GetEffectManager_02057924(void);

extern struct Struct_ov025_021ef9a8 data_ov025_021ef9a8;
extern struct Struct_ov025_021ef988_11 data_ov025_021ef988;

// USA: RunBACTShootEffectCommand_ov025_021e4624
extern "C" ARM int RunBACTShootEffectCommand_ov025_021e4624(struct Struct_ov025_021e4624* command, void* action) {
    GameState* gameState = GameState::GetInstance();
    void* effectManager = GetEffectManager_02057924();
    Struct_ov000_0215440c_4* actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
    Struct_ov000_0215440c_5* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, 0);
    int actorIndex = actor->combatantIndex_20_;
    int targetIndex = target->combatantIndex_e_;
    GameObject* actorObject = gameState->GetGameObjectByIndex(actorIndex);
    GameObject* targetObject = gameState->GetGameObjectByIndex(targetIndex);
    if (actorObject == NULL || targetObject == NULL) {
        ResetBACTCommandState_ov025_021e3158(&data_ov025_021ef9a8);
        return 1;
    }

    if (data_ov025_021ef988.commandStep_20_ == 0) {
        struct EffectParams_02078398_2 effectParams;
        InitEffectParams_02078484(&effectParams);
        Vector3fix actorPosition = actorObject->obj3D_.position_;
        Vector3fix targetPosition = targetObject->obj3D_.position_;
        Vector3fix direction;
        Vector3fix_Subtract(&targetPosition, &actorPosition, &direction);
        direction.y = 0;
        Vector3fix_Normalize(&direction, &direction);
        Vector3fixMultiplyScalar(&direction, command->speed_e_, &effectParams.unknown_20_);
        effectParams.unknown_2c_ = actorObject->obj3D_.position_;
        effectParams.unknown_38_ = actorObject->obj3D_.rotation_;
        effectParams.unknown_44_ = actorObject->obj3D_.GetScale();
        effectParams.unknown_2c_.y += actorObject->obj3D_.GetHeight() / 2;
        if (command->pAnimationName_8_ != NULL) {
            strcpy(effectParams.unknown_0_, command->pAnimationName_8_);
        }
        data_ov025_021ef988.effectObjectIndex_24_ = PlayEffect_02057fb4(effectManager, command->effectId_c_, &effectParams);
        data_ov025_021ef988.commandStep_20_++;
        return 0;
    }

    if (data_ov025_021ef988.commandStep_20_ == 1) {
        GameObject* effectObject = gameState->GetGameObjectByIndex(data_ov025_021ef988.effectObjectIndex_24_);
        if (effectObject == NULL) {
            ResetBACTCommandState_ov025_021e3158(&data_ov025_021ef9a8);
            return 1;
        }
        Vector3fix currentTargetPosition = targetObject->obj3D_.position_;
        Vector3fix effectPosition = effectObject->obj3D_.position_;
        fix32_t distance = Vector3fix_Distance(&currentTargetPosition, &effectPosition);
        fix32_t hitDistance = (actorObject->obj3D_.GetHeight() + targetObject->obj3D_.GetHeight()) / 2;
        if (hitDistance < command->speed_e_ * 2) {
            hitDistance = command->speed_e_ * 2;
        }
        if (distance >= hitDistance) {
            return 0;
        }
        func_02057db8(effectManager, data_ov025_021ef988.effectObjectIndex_24_);
        ResetBACTCommandState_ov025_021e3158(&data_ov025_021ef9a8);
        return 1;
    }

    ResetBACTCommandState_ov025_021e3158(&data_ov025_021ef9a8);
    return 1;
}
