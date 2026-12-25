#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/OverlayId.h"
#include "World/Object3D.h"
#include "Input/Input.h"
#include "Resource/Brightness.h"
#include "Graphics/TextureArena.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif



struct Struct_02018300_3;
struct Struct_0209494c;
struct TextureVRAMArea_0203d028;
struct GameState_02010834;
struct MenuTask_0206f81c_2;
struct Struct_0206f81c_3;
struct Struct_0206f81c_4;
struct Struct_0206f81c_5;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Queue_020469f8;
struct QueueNode_020469f8_2;
struct Struct_ov003_021638e4_2;

#if defined(jpn)
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" void StartMessage_0204500c(void* window, const char* text, int arg2);
extern "C" char data_ov017_021d7f3b;
enum { Enum_ov017_021acdf4_17582 = 0x41fe, Enum_ov017_021acdf4_17584 = 0x4200, Enum_ov017_021acdf4_6578 = 0x17e2, Enum_ov017_021acdf4_2456 = 0x868, Enum_ov017_021acdf4_32648 = 0x7cb4, Enum_ov017_021acdf4_32636 = 0x7ca8 };
#else
enum { Enum_ov017_021acdf4_17582 = 0x44ae, Enum_ov017_021acdf4_17584 = 0x44b0, Enum_ov017_021acdf4_6578 = 0x19b2, Enum_ov017_021acdf4_2456 = 0x998, Enum_ov017_021acdf4_32648 = 0x7f88, Enum_ov017_021acdf4_32636 = 0x7f7c };
#endif

struct Struct_ov017_021abba8_2 {
    unsigned char animName_0_;
    unsigned char unknown_1_[0xf];
    unsigned char animationFlags_10_;
    unsigned char isFixedView_11_0_ : 1;
    unsigned char isViewRelative_11_1_ : 1;
    unsigned char isClipped_11_2_ : 1;
    unsigned char isLoopDisabled_11_3_ : 1;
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
    int velocityX_20_;
    int velocityY_24_;
    int velocityZ_28_;
    Vector3i position_2c_;
    int rotationX_38_;
    int rotationY_3c_;
    int rotationZ_40_;
    Vector3i scale_44_;
};

struct Struct_ov017_021acdf4 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    SafeAllocator allocator_8_;
    char unknown_1c_[0x1c - 8 - sizeof(SafeAllocator)];
    unsigned char state_1c_;
    unsigned char elapsedTicks_1d_;
    unsigned char memberObjectBits_1e_;
    unsigned char targetObjectIndex_1f_;
    Vector3i cameraTarget_20_;
    char unknown_2c_[0x14];
    short loadTaskId_40_;
    char unknown_42_[2];
#if defined(jpn)
    unsigned char choiceList_44_[0x20c - 0x44];
#else
    unsigned char choiceList_44_[0x27c - 0x44];
#endif
    unsigned char unknown_27c_;
    unsigned char unknown_27d_;
    unsigned char isCeilingHit_27e_;
    unsigned char isWatchersWingsUsed_27f_;
    unsigned char isReturningHome_280_;
    unsigned char isZoneEntryDeferred_281_;
    unsigned char isErrorWindowDeferred_282_;
};

extern "C" void* func_0202ae18(void);
extern "C" void* GetEffectManager_02057924(void);
extern "C" void UpdateChoiceList_0205c904(unsigned char* choiceList, int ticks);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" Struct_0209494c* GetNoticeQueue_020936f8(void);
extern "C" int func_0209494c(Struct_0209494c* arg0);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void OpenCommunicationErrorWindow_ov017_021adb50(char* task);
extern "C" unsigned char* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void InitZoneEntry_02070378(char* zoneEntry);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_0205ce94(unsigned char* arg0);
extern "C" int AddEffectResource_02057e6c(void* effectManager, int effectId, SafeAllocator* allocator, void* fileData, unsigned int fileSize, TextureVRAMArea_0203d028* textureVRAMArea);
extern "C" void GetOwnPartyMemberObjectIndices_02010834(GameState_02010834* gameState, int protagonistObjectIndex, int* outMemberObjectIndices, int* outMemberCount);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void PlayEffect_02057fb4(void* effectManager, int effectId, void* params);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" void SendFieldActionEffect_ov017_021ce014(int actorObjectIndex, unsigned short effectKind, unsigned short effectValue, unsigned short memberIndexOrBits);
extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205ebfc(void* manager, int soundEffectIndex, int handle);
void SetBrightness(GameResources* resources, int brightness, int duration);
extern "C" void QueueArrivalEffectTask_ov017_021a65c4(void* gameResources, unsigned char arrivalKind, int isBattleManagerKept);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char* task, int isFullReset);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" void ClearCallToArmsState_0200fb40(void* gameState);
extern "C" int TestRealmOfTheMightyFlags_02011b50(void* gameState, int flagMask);
extern "C" void ResetMenuTask_ov017_021b2174(unsigned char* node);
extern "C" void SetMenuTaskFileName_ov017_021b2ba0(MenuTask_0206f81c_2* menuTask, char* fileName);
extern "C" void SetMenuTaskSetupFunction_ov017_021b2bd0(void* menuTask, int setupFunction, int overlayId);
extern "C" void SetMenuTaskFadeOutSkipped_ov017_021b2bf4(Struct_0206f81c_3* menuTask, unsigned int isFadeOutSkipped);
extern "C" void SetMenuTaskFieldHideSkipped_ov017_021b2c0c(Struct_0206f81c_4* menuTask, unsigned int isFieldHideSkipped);
extern "C" void SetMenuTaskScreenResetOnClose_ov017_021b2bdc(Struct_0206f81c_5* menuTask, unsigned int isScreenReset);
extern "C" void func_ov004_021689d8(SafeAllocator* arg0, void* arg1);
extern "C" void* func_0205ec34(void);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
int IsBrightnessTransitionActive(GameResources* resources);
extern "C" void RemoveEffectResource_02057f00(void* effectManager, int effectId);
extern "C" void UnloadExtraSoundSet_0205ebec(void* manager);
extern "C" void RemoveIdleEventTask_ov017_02197528(void);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void ClearFadeInOnMove_02039d58(unsigned char* object);
extern "C" void EndLocalWirelessSession_ov017_021c37a4(void);
extern "C" void func_ov017_021b11b0(Struct_ov003_021638e4_2* arg0);
extern "C" void PrependToQueue_020469f8(Queue_020469f8* queue, QueueNode_020469f8_2* node);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void InitMemberNoun_020e4c74(void* noun, GameObject* member);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(void* window, int text, int arg2, int arg3);
#endif
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void ShakeCamera_0202ea10(unsigned char* camera, int amplitude, int duration);
extern "C" int GetCameraTargetObjectIndex_020a277c(void* camera);
extern "C" void SetCameraTargetObjectIndex_020a2770(void* camera, short targetObjectIndex);
extern "C" void StopSoundEffect_0205ec20(void* manager, void* handle, int fadeDuration);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(GameResources* gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void FreeTeleportTaskAllocator_ov017_021adb1c(Struct_ov017_021acdf4* task);

extern AllocatorUnion gMainHeap_02114e20;
extern char data_ov017_021d795c;
extern char data_ov017_021d7978;
extern char gSoundEffectManager_02108760;
extern char data_ov017_021d798f;

struct Struct_01ff91ac_21 {
    char unknown_0_[0xa];
    unsigned char unknown_a_;
    void inline_ov017_021acdf4(unsigned char arg0) { unknown_a_ = arg0; }
};

static inline Struct_01ff91ac_21* inline_ov017_021acdf4_2(GameResources* arg0) {
    return (Struct_01ff91ac_21*)arg0->unknown_ptr_array_3afc[0x24];
}

// USA: UpdateTeleportTask_ov017_021acdf4
extern "C" ARM void UpdateTeleportTask_ov017_021acdf4(Struct_ov017_021acdf4* task, Queue_020469f8* queue) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    GameObject* object = gameState->GetUnknownGameObject();
    void* effectManager = GetEffectManager_02057924();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();

    if (object == NULL) {
        task->isFinished_1_ = 1;
        FreeTeleportTaskAllocator_ov017_021adb1c(task);
    }
    unsigned int tickCount = gameState->GetTickCount();
    UpdateChoiceList_0205c904(task->choiceList_44_, tickCount ? tickCount : 1);
    DisablePlayerControl_020397cc((Struct_02018300_3*)object, 1);
    *(short*)((char*)object + 0xb2) = 0;

    if (task->state_1c_ == 0) {
        if (task->isReturningHome_280_ && !func_0209494c(GetNoticeQueue_020936f8())) {
            return;
        }
        ReleaseFileTablesForSpace_020a0cc4(0x7000);
        if (task->isErrorWindowDeferred_282_) {
            OpenCommunicationErrorWindow_ov017_021adb50((char*)task);
        }
        if (task->isZoneEntryDeferred_281_) {
            unsigned char* zoneEntry = GetZoneEntry_0200fd0c(gameState);
            InitZoneEntry_02070378((char*)zoneEntry);
            zoneEntry[2] = 1;
            *(unsigned short*)zoneEntry = 0xc3b5;
            zoneEntry[7] = 1;
            *(short*)(zoneEntry + 0x1c) = 0;
            *(int*)(zoneEntry + 0x10) = 0x48cc;
            *(int*)(zoneEntry + 0x14) = 0x199;
            *(int*)(zoneEntry + 0x18) = -0x733;
            zoneEntry[0x66] = 1;
            zoneEntry[0x65] = 1;
        }
        task->allocator_8_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x7000), 0x7000);
        task->allocator_8_.Reset();
        if (task->isReturningHome_280_) {
            task->loadTaskId_40_ = loader->QueueLoadFile(&data_ov017_021d795c, &task->allocator_8_);
        } else {
            task->loadTaskId_40_ = loader->QueueLoadFile(&data_ov017_021d7978, &task->allocator_8_);
        }
        task->state_1c_ = 0xe;
    } else if (task->state_1c_ == 0xe) {
        if (loader->GetTaskStatus(task->loadTaskId_40_) == 0) {
            return;
        }
        if (task->isReturningHome_280_ && !task->isWatchersWingsUsed_27f_) {
            if (g_keyManager.TestKeysPressed(0x401) == 0 && g_touchInput.released_ == 0) {
                return;
            }
        }
        TextureVRAMArea_0203d028* textureVRAMArea = (TextureVRAMArea_0203d028*)((char (*)[0x70])gameResources->unknown_2cc_)[0x1c];
        ((TextureArena*)(textureVRAMArea))->Reset();
        unsigned int fileSize;
        void* fileData;
        loader->GetLoadedFileByID(task->loadTaskId_40_, &fileData, &fileSize);
        if (fileData == NULL) {
            loader->RemoveTask(task->loadTaskId_40_);
            FreeTeleportTaskAllocator_ov017_021adb1c(task);
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        if (task->isReturningHome_280_ && !task->isWatchersWingsUsed_27f_) {
            func_0205ce94(task->choiceList_44_);
        }
        AddEffectResource_02057e6c(effectManager, 8, &task->allocator_8_, fileData, fileSize, textureVRAMArea);
        loader->RemoveTask(task->loadTaskId_40_);
        task->state_1c_ = 1;
    } else if (task->state_1c_ == 1) {
        int memberCount = 0;
        int memberObjectIndices[5];
        Struct_ov017_021abba8_2 params[5];
        Vector3i var13;
        void* wireless = func_0202ae18();
        GetOwnPartyMemberObjectIndices_02010834((GameState_02010834*)gameState, *(short*)((char*)object + 4), memberObjectIndices, &memberCount);
        for (int i = 0; i < memberCount; i++) {
            task->memberObjectBits_1e_ |= 1 << memberObjectIndices[i];
        }
        if (gameState->GetGameObjectByIndex(0xce) && IsNotLocalWirelessGuest_0202c508(wireless)) {
            memberObjectIndices[memberCount] = 0xce;
            task->memberObjectBits_1e_ |= 0x10;
            memberCount++;
        }
        GameObject* var16 = gameState->GetUnknownGameObject();
        int leaderObjectIndex = -1;
        if (var16) {
            leaderObjectIndex = *(short*)((char*)var16 + 4);
        }
        for (int i = 0; i < memberCount; i++) {
            GameObject* member = gameState->GetGameObjectByIndex(memberObjectIndices[i]);
            if (member && ((Object3D*)member)->IsVisible() && ((Object3D*)member)->GetInheritedAlpha()) {
                if (TestFlags04((GameResources*)gameResources, 4) == 0 || leaderObjectIndex == memberObjectIndices[i]) {
                    params[i].animName_0_ = 0;
                    params[i].animationFlags_10_ = 1;
                    params[i].startDelay_12_ = 0;
                    params[i].parentObjectIndex_14_ = -1;
                    params[i].parentBoneIndex_16_ = -1;
                    params[i].lifetime_18_ = -1;
                    params[i].soundEffectIndex_1a_ = -1;
                    params[i].soundEffectTime_1c_ = -0x1000;
                    params[i].velocityX_20_ = 0;
                    params[i].velocityY_24_ = 0;
                    params[i].velocityZ_28_ = 0;
                    params[i].position_2c_.x = 0;
                    params[i].position_2c_.y = 0;
                    params[i].position_2c_.z = 0;
                    params[i].rotationX_38_ = 0;
                    params[i].rotationY_3c_ = 0;
                    params[i].rotationZ_40_ = 0;
                    params[i].scale_44_.x = 0x1000;
                    params[i].scale_44_.y = 0x1000;
                    params[i].scale_44_.z = 0x1000;
                    params[i].isFixedView_11_0_ = 0;
                    params[i].isViewRelative_11_1_ = 0;
                    params[i].isClipped_11_2_ = 1;
                    params[i].isLoopDisabled_11_3_ = 0;
                    params[i].isLifetimeOverridden_11_4_ = 0;
                    params[i].isKeptAlive_11_5_ = 0;
                    params[i].isWrappedWithShip_11_6_ = 0;
                    params[i].isWrappedWithStarflight_11_7_ = 0;
                    params[i].position_2c_ = ((Object3D*)member)->position_;
                    params[i].scale_44_ = ((Object3D*)member)->GetScale();
                    PlayEffect_02057fb4(effectManager, 8, &params[i]);
                }
            }
        }
        int var20;
        unsigned char memberObjectBits;
        if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18()) && (memberObjectBits = task->memberObjectBits_1e_) != 0) {
            var20 = *(short*)((char*)object + 4);
            SendFieldActionEffect_ov017_021ce014(var20, 3, (int)((Object3D*)object)->GetField06(), memberObjectBits);
        }
        if (task->isReturningHome_280_) {
            LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, 0xa3, 0xa3);
            PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, 5, 0);
        } else {
            LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, 0xb2, 0xb2);
            PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, 0, 0);
        }
        task->state_1c_++;
    } else if (task->state_1c_ == 2) {
        task->elapsedTicks_1d_ += gameState->GetTickCount();
        unsigned int waitTicks = task->isReturningHome_280_ ? 0x19 : 0x28;
        if (waitTicks < task->elapsedTicks_1d_) {
            for (int i = 0; i < 5; i++) {
                if (task->memberObjectBits_1e_ & (1 << i)) {
                    GameObject* member = gameState->GetGameObjectByIndex(i != 4 ? i : 0xce);
                    if (member) {
                        ((Object3D*)member)->EnableFlag(1);
                    }
                }
            }
            if (task->isCeilingHit_27e_) {
                task->state_1c_ = 0xa;
            } else {
                task->state_1c_++;
            }
        }
    } else if (task->state_1c_ == 3) {
        task->elapsedTicks_1d_ += gameState->GetTickCount();
        if (task->elapsedTicks_1d_ > 0x64) {
            if (task->isWatchersWingsUsed_27f_) {
                SetBrightness(gameResources, 0x10, 0x1e);
            } else {
                SetBrightness(gameResources, -0x10, 0x1e);
            }
            task->state_1c_++;
        }
    } else if (task->state_1c_ == 4) {
        task->elapsedTicks_1d_ += gameState->GetTickCount();
        if (task->elapsedTicks_1d_ > 0x8c) {
            for (int i = 0; i < 5; i++) {
                if (task->memberObjectBits_1e_ & (1 << i)) {
                    GameObject* member = gameState->GetGameObjectByIndex(i != 4 ? i : 0xce);
                    if (member) {
                        ((Object3D*)member)->DisableFlag(1);
                    }
                }
            }
            if (!task->unknown_27c_) {
                if (task->isReturningHome_280_) {
                    QueueArrivalEffectTask_ov017_021a65c4(gameResources, 2, task->unknown_27d_);
                } else {
                    QueueArrivalEffectTask_ov017_021a65c4(gameResources, 0, task->unknown_27d_);
                }
                if (task->isReturningHome_280_ && !task->isWatchersWingsUsed_27f_) {
                    inline_ov017_021acdf4_2(gameResources)->inline_ov017_021acdf4(1);
                }
            }
            if (task->unknown_27c_) {
                unsigned char* zoneEntry;
                GameResources* var28;
                GameState* gameState;
                Struct_ov017_021acdf4* var30;
                gameState = GameState::GetInstance();
                zoneEntry = GetZoneEntry_0200fd0c(gameState);
                var28 = GetGameResources();
                var30 = (Struct_ov017_021acdf4*)var28->unknown_ptr_array_3afc[9];
                InitZoneEntry_02070378((char*)zoneEntry);
                zoneEntry[4] = 0;
                zoneEntry[5] = 1;
                *(unsigned short*)zoneEntry = *(unsigned short*)((char*)gameState + Enum_ov017_021acdf4_32648);
                *(Vector3i*)(zoneEntry + 0x10) = *(Vector3i*)((char*)gameState + Enum_ov017_021acdf4_32636);
                zoneEntry[7] = 1;
                zoneEntry[0x62] = 1;
                zoneEntry[0x63] = var30->unknown_27d_;
                if (*(unsigned short*)((char*)gameState + Enum_ov017_021acdf4_32648) == 0x2710) {
                    *(short*)zoneEntry = 0x170c;
                    *(int*)(zoneEntry + 0x10) = -0x7000;
                    *(int*)(zoneEntry + 0x14) = 0x2e1;
                    *(int*)(zoneEntry + 0x18) = 0;
                    if (zoneEntry[0x63]) {
                        zoneEntry[0x64] = 1;
                    }
                }
                ResetZoneLoadTask_ov017_0219e310((unsigned char*)var28->unknown_ptr_array_36fc[4], 0);
                AppendToQueue_020469b4((Queue_0201bdac_2*)var28->unknown_ptr_array_36fc[0], (QueueNode_0201bdac*)var28->unknown_ptr_array_36fc[4]);
                ClearCallToArmsState_0200fb40(gameState);
                QueueArrivalEffectTask_ov017_021a65c4(gameResources, 0, task->unknown_27d_);
            } else if (TestRealmOfTheMightyFlags_02011b50(gameState, 1)) {
                Queue_0201bdac_2* queue;
                unsigned char* menuTask = (unsigned char*)gameResources->unknown_ptr_array_3afc[0x14];
                queue = (Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0];
                ResetMenuTask_ov017_021b2174(menuTask);
                SetMenuTaskFileName_ov017_021b2ba0((MenuTask_0206f81c_2*)menuTask, &data_ov017_021d798f);
                SetMenuTaskSetupFunction_ov017_021b2bd0(menuTask, (int)func_ov004_021689d8, OVERLAY_ID(4));
                SetMenuTaskFadeOutSkipped_ov017_021b2bf4((Struct_0206f81c_3*)menuTask, 1);
                SetMenuTaskFieldHideSkipped_ov017_021b2c0c((Struct_0206f81c_4*)menuTask, 1);
                SetMenuTaskScreenResetOnClose_ov017_021b2bdc((Struct_0206f81c_5*)menuTask, 0);
                AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)menuTask);
            }
            if (IsNotLocalWirelessGuest_0202c508(func_0202ae18())) {
                unsigned char* flagManager = (unsigned char*)func_0205ec34();
                SetFlag_0206df6c(flagManager, flagManager + 0x8c, 0x113d, 1);
            }
            if (task->isWatchersWingsUsed_27f_) {
                task->state_1c_ = 6;
            } else {
                task->state_1c_++;
            }
        }
    } else if (task->state_1c_ == 5) {
        if (IsBrightnessTransitionActive(gameResources)) {
            return;
        }
        RemoveEffectResource_02057f00(effectManager, 8);
        UnloadExtraSoundSet_0205ebec(&gSoundEffectManager_02108760);
        RemoveIdleEventTask_ov017_02197528();
        task->isFinished_1_ = 1;
        EnablePlayerControl_020397c0(object);
        ((Object3D*)object)->SetInheritedAlpha(0x1f);
        ClearFadeInOnMove_02039d58((unsigned char*)object);
        FreeTeleportTaskAllocator_ov017_021adb1c(task);
        LoadFileTables_020a0c0c();
        if (task->isReturningHome_280_) {
            EndLocalWirelessSession_ov017_021c37a4();
        }
        *(short*)((char*)gameResources + Enum_ov017_021acdf4_17582) = 0;
        *(short*)((char*)gameResources + Enum_ov017_021acdf4_17584) = 0;
    } else if (task->state_1c_ == 6) {
        if (IsBrightnessTransitionActive(gameResources)) {
            return;
        }
        Struct_ov003_021638e4_2* node = (Struct_ov003_021638e4_2*)gameResources->unknown_ptr_array_3afc[0xe];
        func_ov017_021b11b0(node);
        PrependToQueue_020469f8(queue, (QueueNode_020469f8_2*)node);
        task->state_1c_ = 5;
    } else if (task->state_1c_ == 0xa) {
        task->elapsedTicks_1d_ += gameState->GetTickCount();
        if (task->elapsedTicks_1d_ > 0x37) {
            for (int i = 0; i < 5; i++) {
                if (task->memberObjectBits_1e_ & (1 << i)) {
                    char* member = (char*)gameState->GetPartyMemberByIndex(i != 4 ? i : 0xce);
                    if (member) {
                        ((Object3D*)member)->DisableFlag(1);
                        *(short*)(member + 0x12c) = 0;
                        *(int*)(member + 0x124) = *(int*)(member + 0x48) + 0x9ccc;
                        *(int*)(member + 0x128) = *(int*)(member + 0x48);
                    }
                }
            }
            char* messageWindow = (char*)GetMessageWindow_020421a0();
#if defined(jpn)
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, *(char**)((char*)gameState->GetUnknownGameObject() + 0x134));
            StartMessage_0204500c(messageWindow, &data_ov017_021d7f3b, 0);
#else
            char noun[0xc];
            InitMemberNoun_020e4c74(noun, gameState->GetUnknownGameObject());
            *(char**)messageWindow = noun;
            StartMessage_0204500c(messageWindow, ((int)GetGameString((eGameString)(0x39))), 0, 0xe3);
#endif
            messageWindow[Enum_ov017_021acdf4_6578] = 0;
            *(int*)(messageWindow + Enum_ov017_021acdf4_2456) = 1;
            unsigned char* camera = (unsigned char*)GetFollowCamera_020100f8((char*)gameState);
            ShakeCamera_0202ea10(camera, 0xcc, 0x3e8);
            task->cameraTarget_20_ = *(Vector3i*)(camera + 0x10);
            task->targetObjectIndex_1f_ = GetCameraTargetObjectIndex_020a277c(camera);
            SetCameraTargetObjectIndex_020a2770(camera, -1);
            *(Vector3i*)(camera + 0x10) = task->cameraTarget_20_;
            StopSoundEffect_0205ec20(&gSoundEffectManager_02108760, 0, 0);
            PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, 1, 0);
            task->state_1c_++;
        }
    } else if (task->state_1c_ == 0xb) {
        *(Vector3i*)((char*)GetFollowCamera_020100f8((char*)gameState) + 0x10) = task->cameraTarget_20_;
        int isEveryJumpFinished = 1;
        for (int i = 0; i < 5; i++) {
            if (task->memberObjectBits_1e_ & (1 << i)) {
                char* member = (char*)gameState->GetPartyMemberByIndex(i != 4 ? i : 0xce);
                if (member && *(int*)(member + 0x124)) {
                    isEveryJumpFinished = 0;
                }
            }
        }
        if (isEveryJumpFinished) {
            task->elapsedTicks_1d_ = 0;
            task->state_1c_++;
        }
        return;
    } else if (task->state_1c_ == 0xc) {
        task->elapsedTicks_1d_ += gameState->GetTickCount();
        if (task->elapsedTicks_1d_ > 10) {
            task->state_1c_++;
        }
    } else if (task->state_1c_ == 0xd) {
        char* messageWindow = (char*)GetMessageWindow_020421a0();
        SetCameraTargetObjectIndex_020a2770((void*)GetFollowCamera_020100f8((char*)gameState), task->targetObjectIndex_1f_);
        RemoveEffectResource_02057f00(effectManager, 8);
        UnloadExtraSoundSet_0205ebec(&gSoundEffectManager_02108760);
        for (int i = 0; i < 5; i++) {
            if (task->memberObjectBits_1e_ & (1 << i)) {
                GameObject* member = gameState->GetGameObjectByIndex(i != 4 ? i : 0xce);
                if (member) {
                    ((Object3D*)member)->DisableFlag(1);
                }
            }
        }
        task->isFinished_1_ = 1;
        RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
        EnablePlayerControl_020397c0(object);
        ResetMessageWindow_02043204(messageWindow);
        FreeTeleportTaskAllocator_ov017_021adb1c(task);
        LoadFileTables_020a0c0c();
    }
}
