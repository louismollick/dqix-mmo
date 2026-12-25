#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct Struct_ov025_021dc940 {
    char unknown_0_[0x8e14];
    signed char battleOutcome_8e14_;
    char unknown_8e15_[0x8e24 - 0x8e15];
    int actionCount_8e24_;
};

struct Struct_ov025_021dc940_3 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
};

struct Struct_ov025_021dc940_4 {
    char unknown_0_[0xb];
    unsigned char unknown_b_0_ : 2;
    unsigned char isExtraAction_b_2_ : 1;
    char unknown_c_[4];
    Struct_ov025_021dc940_3* pFirstActor_10_;
};

struct Struct_ov025_021dc940_5 {
    char unknown_0_[RG(0x29c, 0x218)];
    Struct_ov025_021dc940* pBattle_29c_;
    char unknown_2a0_[RG(0x4d4 - 0x2a0, 0x450 - 0x21c)];
    char resultDisplays_4d4_[0x890 - 0x4d4];
    char messageQueue_890_[0xc18 - 0x890];
    char battleCamera_c18_[0xc88 - 0xc18];
    int cameraOrbit_c88_[3];
    char unknown_c94_[RG(0x3760 - 0xc94, 0x371c - 0xc10)];
    char battleUI_3760_[RG(0x55d8 - 0x3760, 0x57c8 - 0x371c)];
    int unknown_55d8_;
    char unknown_55dc_[RG(0x6e4b - 0x55dc, 0x703b - 0x57cc)];
    unsigned char redirectStep_6e4b_;
    unsigned char deferredCallIndex_6e4c_;
    char unknown_6e4d_[0x6efc - 0x6e4d];
    short reflectTargetIndex_6efc_;
    unsigned char reflectStep_6efe_;
    char unknown_6eff_[0x6fd4 - 0x6eff];
    unsigned char hasLightingFadeStarted_6fd4_;
    char unknown_6fd5_[3];
    unsigned char isSoundStoppedOnMiss_6fd8_;
    char unknown_6fd9_[3];
    Vector3i effectOffset_6fdc_;
    unsigned char hasEffectOffset_6fe8_;
    char unknown_6fe9_[0x6ff8 - 0x6fe9];
    unsigned char unknown_6ff8_;
    unsigned char isEffectRaised_6ff9_;
    char unknown_6ffa_[0x7747 - 0x6ffa];
    unsigned char isIdleMotionSet_7747_;
};

struct Struct_02109bf4_5;

extern "C" void* GetEffectManager_02057924(void);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectAllEnemyCombatantIndices_ov000_0215ec1c(void* battle, short* indices, int maxCount, int arg3);
extern "C" int CountActiveEffectSlots_02058618(void* arg0);
extern "C" unsigned char* GetBattleNumberPopups_02039e70(void);
extern "C" int func_0203a5d0(unsigned char* arg0);
extern "C" int IsBattleMessageQueueIdle_ov025_021ed2f4(void* messageQueue);
extern "C" int IsResultDisplayListEmpty_ov025_021ed0fc(void* resultDisplays);
extern "C" int IsJinglePlaying_0209ca2c(void* manager);
struct Struct_02010604;
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void __clear(void* arg0, int arg1);
extern "C" Struct_ov025_021dc940_4* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
extern "C" void func_ov000_021754e0(int, int);
extern "C" void func_ov000_0218142c(void* arg0, int arg1);
extern "C" void SetCameraOrbitEasing_ov000_0216f1e4(void* camera, int* targetOrbit, int easingDamping, int arg3);
extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" void StopJingle_0209c7fc(void* manager);
extern "C" void StopJingleAndResumeMusic_0209c73c(Struct_02109bf4_5* manager);
extern "C" void ClearActionLine_02048994(void);

extern int gMusicManager_02109bf4;

static inline unsigned char inline_ov025_021dc940(GameObject* arg0) {
    return *((unsigned char*)arg0 + 0xbe);
}

static inline int inline_ov025_021dc940_2(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

struct Struct_ov025_021dc940_2 { char unknown_0_[RG(0x5d8, 0x7c8)]; int actionIndex_5d8_; };

// USA: TryFinishBattleActionPlayback_ov025_021dc940
extern "C" ARM int TryFinishBattleActionPlayback_ov025_021dc940(Struct_ov025_021dc940_5* battleScene) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov025_021dc940* battle = battleScene->pBattle_29c_;
    void* effectManager = GetEffectManager_02057924();

    unsigned char redirectStep = battleScene->redirectStep_6e4b_;
    if (redirectStep != 0) {
        if (redirectStep == 3) {
            battleScene->redirectStep_6e4b_ = 4;
            battleScene->deferredCallIndex_6e4c_ = 0;
        }
        return 0;
    }
    if ((int)battleScene->reflectStep_6efe_ > 0) {
        return 0;
    }

    short combatantIndices[16];
    int combatantCount = 0;
    combatantCount = combatantCount + CollectPartyCombatantIndices_ov000_0215e9fc(battle, combatantIndices, 0x10, combatantCount);
    combatantCount = combatantCount + CollectAllEnemyCombatantIndices_ov000_0215ec1c(battle, combatantIndices + combatantCount, 0x10 - combatantCount, 0);

    for (int i = 0; i < combatantCount; i++) {
        GameObject* combatant = gameState->GetCombatantByIndex(combatantIndices[i]);
        if (combatant != NULL && (inline_ov025_021dc940(combatant) == 4 || inline_ov025_021dc940(combatant) == 3)) {
            return 0;
        }
    }

    if (CountActiveEffectSlots_02058618(effectManager) > 0) {
        return 0;
    }
    if (func_0203a5d0(GetBattleNumberPopups_02039e70()) == 0) {
        return 0;
    }
    if (IsBattleMessageQueueIdle_ov025_021ed2f4(battleScene->messageQueue_890_) == 0) {
        return 0;
    }
    if (IsResultDisplayListEmpty_ov025_021ed0fc(battleScene->resultDisplays_4d4_) == 0) {
        return 0;
    }
    if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4) != 0) {
        return 0;
    }

    int isTransitioning = 0;
    for (int i = 0; i < combatantCount; i++) {
        GameObject* combatant = gameState->GetCombatantByIndex(combatantIndices[i]);
        if (combatant == NULL) {
            continue;
        }
        combatant->obj3D_.SetAnimationPlaybackSpeed(0x1000, 0);
        if (battleScene->isIdleMotionSet_7747_ == 0) {
            unsigned char motion = inline_ov025_021dc940(combatant);
            if (motion != 4 && motion != 6) {
                SetMotion_02033b88((Struct_02010604*)combatant, 0);
            }
        }
        if (combatant->obj3D_.IsVisible() && combatant->obj3D_.IsTransitioningAnimations()) {
            isTransitioning = 1;
        }
    }
    battleScene->isIdleMotionSet_7747_ = 1;
    if (isTransitioning) {
        return 0;
    }
    battleScene->isIdleMotionSet_7747_ = 0;

    Vector3i zeroVector;
    __clear(&zeroVector, sizeof(zeroVector));
    battleScene->effectOffset_6fdc_ = zeroVector;
    battleScene->hasEffectOffset_6fe8_ = 0;
    battleScene->isSoundStoppedOnMiss_6fd8_ = 0;
    battleScene->isEffectRaised_6ff9_ = 0;
    battleScene->reflectTargetIndex_6efc_ = -1;
    battleScene->unknown_6ff8_ = 0;
    battleScene->hasLightingFadeStarted_6fd4_ = 0;

    Struct_ov025_021dc940_4* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
    Struct_ov025_021dc940_3* actor;
    if (action != NULL && (actor = action->pFirstActor_10_) != NULL && !action->isExtraAction_b_2_) {
        int actorIndex = actor->combatantIndex_20_;
        if (inline_ov025_021dc940_2(actorIndex)) {
            func_ov000_021754e0((int)battleScene->battleUI_3760_, actorIndex);
            func_ov000_0218142c(battleScene->battleUI_3760_, actorIndex);
        }
    }
    SetCameraOrbitEasing_ov000_0216f1e4(battleScene->battleCamera_c18_, battleScene->cameraOrbit_c88_, 0, 0);
    CloseMessageWindow_02043124(GetMessageWindow_020421a0());

    Struct_ov025_021dc940* currentBattle = battleScene->pBattle_29c_;
    if (((Struct_ov025_021dc940_2*)((int)battleScene + 0x5000))->actionIndex_5d8_ == currentBattle->actionCount_8e24_ - 1 && currentBattle->battleOutcome_8e14_ != 0) {
        StopJingle_0209c7fc(&gMusicManager_02109bf4);
    } else {
        StopJingleAndResumeMusic_0209c73c((Struct_02109bf4_5*)&gMusicManager_02109bf4);
    }
    ClearActionLine_02048994();
    return 1;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
