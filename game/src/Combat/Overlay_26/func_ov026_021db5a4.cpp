#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Matrix.h"
#include "Resource/Brightness.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define data_ov026_021dedec data_ov026_021df3f8
#endif

struct Struct_ov000_02161e30;
struct Struct_ov000_0217e870_2;
struct Combatant_02049f50;

struct TextureVRAMArea_0203d028 {
    unsigned int unknown_0_[10];
    unsigned int savedImageState_28_[10];
    unsigned int imageAllocation_50_;
    unsigned int imageSize_54_;
    unsigned int basePaletteState_58_[2];
    unsigned int savedPaletteState_60_[2];
};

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
    int unknown_20_;
    int velocityY_24_;
    int velocityZ_28_;
    Vector3fix unknown_2c_;
    Vector3fix unknown_38_;
    Vector3fix unknown_44_;
};

struct BattleScene_ov000_02160da0 {
    char unknown_0_[0x30];
    SafeAllocator unknown_30_;
#if defined(jpn)
    char unknown_44_[0x1d4];
#else
    char unknown_44_[0x258];
#endif
    Struct_ov000_02161e30* pBattle_29c_;
    Struct_ov000_0217e870_2* unknown_2a0_;
#if defined(jpn)
    char unknown_220_[0x34fc];
    char unknown_3760_[0x1faa];
#else
    char unknown_2a4_[0x34bc];
    char unknown_3760_[0x1d72];
#endif
    unsigned short unknown_54d2_;
#if defined(jpn)
    char unknown_56c8_[0x2239];
#else
    char unknown_54d4_[0x223d];
#endif
    unsigned char isExtraSoundSetLoaded_7711_;
    signed char unknown_7712_;
    char unknown_7713_[0x1];
    short loadTaskId_7714_;
    short unknown_7716_[4];
    short loadTaskId_771e_;
    short loadTaskId_7720_;
    short unknown_7722_;
    short effectObjectIndex_7724_;
    short unknown_7726_;
    char unknown_7728_[0x21];
    unsigned char unknown_7749_;
    char unknown_774a_[0x2];
    SafeAllocator unknown_774c_;
    TextureVRAMArea_0203d028 unknown_7760_;
};

struct Struct_ov026_021db5a4 {
    unsigned char effectIds_0_[3];
};

struct Struct_ov026_021de6a0 {
#if defined(jpn)
    char unknown_0_[0x4];
#else
    char unknown_0_[0xa];
#endif
    Struct_ov026_021db5a4 effectIds_a_;
#if defined(jpn)
    char unknown_7_[0x5];
#else
    char unknown_d_[0xb];
#endif
};

void SetBrightness(GameResources*, int, int);
int IsBrightnessTransitionActive(GameResources*);
void SetMainBrightness(GameResources*, int, int);
extern "C" void LoadExtraSoundSet_0205eb54(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205eb90(void* manager, int soundEffectIndex, int handle);
extern "C" void UnloadExtraSoundSet_0205eb80(void* manager);
extern "C" void InitEffectParams_02078484(EffectParams_02078398_2* params);
extern "C" int PlayEffect_02057fb4(void* effectManager, int effectId, void* params);
extern "C" void FadeCombatantAlpha_02049f50(Combatant_02049f50* combatant, int alpha, int duration);
extern "C" void func_ov000_021637c8(void* arg0);
extern "C" void func_ov000_021636ac(void* arg0);
extern "C" void RestoreBattleZoneModelVisibility_ov000_02163710(void* battleScene, int isForced);
extern "C" void MoveAllCombatantsToLineupPositions_ov000_02167e6c(unsigned char* battleScene);

extern "C" {
void* GetEffectManager_02057924();
int AddEffectResource_02057e6c(void* effectManager, int effectId, SafeAllocator* allocator, void* fileData, unsigned int fileSize, TextureVRAMArea_0203d028* textureVRAMArea);
void RemoveEffectResource_02057f00(void* effectManager, int effectId);
int func_ov000_021759f4(void* arg0);
void func_ov000_02175808(void* arg0);
void SetObjectsVisibleBySelector_ov000_021626a0(BattleScene_ov000_02160da0* battleScene, int selector, int isVisible);
void func_ov000_02163894(BattleScene_ov000_02160da0* arg0);
void UpdateDelayedStartAnimations_ov000_02163928(BattleScene_ov000_02160da0* battleScene);
void LoadPartyLineupScene_ov026_021dc440(SafeAllocator* allocator, BattleScene_ov000_02160da0* battleScene, Struct_ov000_02161e30* battle, Struct_ov000_0217e870_2* battleSetup, const char* animationName);
int UpdatePartyLineupScene_ov026_021dc040(SafeAllocator* allocator, BattleScene_ov000_02160da0* battleScene, Struct_ov000_02161e30* battle, Struct_ov000_0217e870_2* battleSetup);
}

extern const char gCoOpDeGracePartyEffectPath_ov026_021dee0c[];
extern const char gCoOpDeGraceScreenEffectPath_ov026_021dee23[];
extern const char gCoOpDeGraceBannerPath_ov026_021dee3a[];
extern const char data_ov026_021dedec[];
extern const Struct_ov026_021de6a0 data_ov026_021de6a0;
extern char gSoundEffectManager_02108760[];

// USA: UpdateCoOpDeGraceIntro_ov026_021db5a4
extern "C" ARM void UpdateCoOpDeGraceIntro_ov026_021db5a4(BattleScene_ov000_02160da0* battleScene) {
    GameResources* gameResources = GetGameResources();

    if (battleScene->unknown_7712_ == 0) {
        if (func_ov000_021759f4(battleScene->unknown_3760_)) {
            battleScene->unknown_774c_.Reset();
            ((TextureArena*)(&battleScene->unknown_7760_))->Reset();
            battleScene->loadTaskId_7714_ = battleScene->loadTaskId_771e_ = battleScene->loadTaskId_7720_ = -1;
            SetBrightness(gameResources, -0x10, 0xf);
            battleScene->loadTaskId_7714_ = BackgroundLoader::GetInstance()->QueueLoadFile(gCoOpDeGracePartyEffectPath_ov026_021dee0c, &battleScene->unknown_774c_);
            battleScene->loadTaskId_771e_ = BackgroundLoader::GetInstance()->QueueLoadFile(gCoOpDeGraceScreenEffectPath_ov026_021dee23, &battleScene->unknown_774c_);
            battleScene->loadTaskId_7720_ = BackgroundLoader::GetInstance()->QueueLoadFile(gCoOpDeGraceBannerPath_ov026_021dee3a, &battleScene->unknown_774c_);
            battleScene->unknown_7712_ = 1;
            battleScene->unknown_7749_ = 1;
        }
    } else if (battleScene->unknown_7712_ == 1) {
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        if (backgroundLoader->GetTaskStatus(battleScene->loadTaskId_771e_) && backgroundLoader->GetTaskStatus(battleScene->loadTaskId_7720_) &&
            backgroundLoader->GetTaskStatus(battleScene->loadTaskId_7714_) && !IsBrightnessTransitionActive(gameResources)) {
            short* loadTaskIdEntry;
            unsigned char* effectIdEntry;
            int i;
            short loadTaskIds[3] = {battleScene->loadTaskId_7714_, battleScene->loadTaskId_771e_, battleScene->loadTaskId_7720_};
            Struct_ov026_021db5a4 effectIdList = data_ov026_021de6a0.effectIds_a_;
            effectIdEntry = effectIdList.effectIds_0_;
            loadTaskIdEntry = loadTaskIds;
            for (i = 0; i < 3; i++) {
                void* fileData;
                unsigned int fileSize;
                backgroundLoader->GetLoadedFileByID(*loadTaskIdEntry, &fileData, &fileSize);
                AddEffectResource_02057e6c(GetEffectManager_02057924(), *effectIdEntry, &battleScene->unknown_774c_, fileData, fileSize, &battleScene->unknown_7760_);
                backgroundLoader->RemoveTask(*loadTaskIdEntry);
                effectIdEntry++;
                loadTaskIdEntry++;
            }
            battleScene->loadTaskId_7714_ = battleScene->loadTaskId_771e_ = battleScene->loadTaskId_7720_ = -1;
            SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x26, 1);
            SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x27, 0);
            MoveAllCombatantsToLineupPositions_ov000_02167e6c((unsigned char*)battleScene);
            battleScene->unknown_7712_ = 2;
        }
    } else if (battleScene->unknown_7712_ == 2) {
        EffectParams_02078398_2 params;
        LoadExtraSoundSet_0205eb54(gSoundEffectManager_02108760, 0x1b3, 0x1b3);
        PlayExtraSoundEffect_0205eb90(gSoundEffectManager_02108760, 1, 0);
        battleScene->isExtraSoundSetLoaded_7711_ = 1;
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x26, 0);
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x27, 0);
        SetFlags04((GameResources*)gameResources, 0x100000);
        InitEffectParams_02078484(&params);
        params.isFixedView_11_0_ = 1;
        params.animationFlags_10_ = 1;
        params.unknown_44_.x = 0x800;
        params.unknown_44_.y = 0x800;
        params.unknown_44_.z = 0x800;
        params.unknown_2c_.x = 0;
        params.unknown_2c_.z = 0;
        params.unknown_2c_.y = -0xa000;
        battleScene->unknown_7722_ = PlayEffect_02057fb4(GetEffectManager_02057924(), 0x1d, &params);
        battleScene->effectObjectIndex_7724_ = PlayEffect_02057fb4(GetEffectManager_02057924(), 0x1e, &params);
        battleScene->unknown_7726_ = 0;
        SetMainBrightness(gameResources, 0, 0xf);
        battleScene->unknown_7712_ = 3;
    } else if (battleScene->unknown_7712_ == 3) {
        int isEffectEnding = 0;
        GameObject* effectObject = GameState::GetInstance()->GetGameObjectByIndex(battleScene->unknown_7722_);
        if (effectObject != NULL) {
            int normalizedTimeStep = effectObject->obj3D_.normalizedAnimationTime_ - effectObject->obj3D_.prevFrameNormalizedAnimationTime_;
            if (normalizedTimeStep > 0) {
                int animationLength = fix32_Divide(effectObject->obj3D_.animationTime_ - effectObject->obj3D_.prevFrameAnimationTime_, normalizedTimeStep);
                int remainingTime = (int)(((long long)animationLength * (0x1000 - effectObject->obj3D_.normalizedAnimationTime_) + 0x800) >> 12);
                if (remainingTime <= 0x1e000) {
                    isEffectEnding = 1;
                }
            }
        }
        if (effectObject == NULL || isEffectEnding) {
            battleScene->unknown_7726_ = 0;
            SetMainBrightness(gameResources, -0x10, 0xf);
            battleScene->unknown_7712_ = 4;
        }
    } else if (battleScene->unknown_7712_ == 4) {
        if (!IsBrightnessTransitionActive(gameResources)) {
            SetMainBrightness(gameResources, -0x10, 0);
            RemoveEffectResource_02057f00(GetEffectManager_02057924(), 0x1d);
            RemoveEffectResource_02057f00(GetEffectManager_02057924(), 0x1e);
            battleScene->unknown_7722_ = battleScene->effectObjectIndex_7724_ = -1;
            SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0x26, 1);
            ClearFlags04((GameResources*)gameResources, 0x100000);
            battleScene->unknown_7712_ = 5;
        }
    } else if (battleScene->unknown_7712_ == 5) {
        EffectParams_02078398_2 params;
        UnloadExtraSoundSet_0205eb80(gSoundEffectManager_02108760);
        battleScene->isExtraSoundSetLoaded_7711_ = 0;
        SetMainBrightness(gameResources, -0x10, 0);
        GameState* gameState = GameState::GetInstance();
        InitEffectParams_02078484(&params);
        for (int i = 0; i < 4; i++) {
            GameObject* combatant = gameState->GetCombatantByIndex(i);
            if (combatant != NULL) {
                FadeCombatantAlpha_02049f50((Combatant_02049f50*)combatant, 0x1f, 0);
            }
            params.parentObjectIndex_14_ = i;
            params.animationFlags_10_ = 0;
            battleScene->unknown_7716_[i] = PlayEffect_02057fb4(GetEffectManager_02057924(), 0x12, &params);
        }
        func_ov000_02175808(battleScene->unknown_3760_);
        battleScene->unknown_54d2_ |= 0x200;
        func_ov000_021637c8(battleScene);
        LoadPartyLineupScene_ov026_021dc440(&battleScene->unknown_774c_, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_, data_ov026_021dedec);
        func_ov000_02163894(battleScene);
        func_ov000_021636ac(battleScene);
        battleScene->unknown_7712_ = 6;
        LoadExtraSoundSet_0205eb54(gSoundEffectManager_02108760, 0x1b3, 0x1b3);
        PlayExtraSoundEffect_0205eb90(gSoundEffectManager_02108760, 2, 0);
        battleScene->isExtraSoundSetLoaded_7711_ = 1;
    } else if (battleScene->unknown_7712_ == 6) {
        UpdateDelayedStartAnimations_ov000_02163928(battleScene);
        if (UpdatePartyLineupScene_ov026_021dc040(&battleScene->unknown_30_, battleScene, battleScene->pBattle_29c_, battleScene->unknown_2a0_)) {
            RestoreBattleZoneModelVisibility_ov000_02163710(battleScene, 0);
            battleScene->unknown_7712_ = -1;
        }
    } else if (battleScene->unknown_7712_ == -1) {
        UpdateDelayedStartAnimations_ov000_02163928(battleScene);
    }
}
