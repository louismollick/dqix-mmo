#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Resource/MessageSystem.h"
#include "Resource/GameResources.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define func_02099950 func_0209b684
#endif

#if defined(jpn)
#define func_02033fa0 func_02033ad8
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02011584 func_020112f4
#endif

#if defined(jpn)
#define data_ov010_02184a80 data_ov010_02185b40
#define data_ov010_02184aa6 data_ov010_02185b54
#endif

extern AllocatorUnion gMainHeap_02114e20;
extern int gSoundEffectManager_02108760;
extern const char data_ov010_02184a80[];
extern const char data_ov010_02184a95[];
extern const char data_ov010_02184aa6[];

struct Struct_ov010_021842d8;
extern "C" void EndPitfallTask_ov010_021842d8(struct Struct_ov010_021842d8* taskData);

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);

struct StringList_020727d8 {
    void* unknown_0_;
    short unknown_4_;
    short unknown_6_;
};
extern "C" void ResetStringList_020727d8(struct StringList_020727d8* stringList);
extern "C" void LoadStringList_020728ac(void* stringList, void* allocator, void* scriptData, int scriptSize, int idFilter, int idFilterCount, int skippedStringCount);

struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205ebfc(void* manager, int soundEffectIndex, int handle);
extern "C" void UnloadExtraSoundSet_0205ebec(void* manager);

struct GroundAttributes_0204bd7c;
extern "C" unsigned short GetBattleZoneId_0204bd7c(struct GroundAttributes_0204bd7c* groundAttributes);

struct Struct_02099950 {
    unsigned short unknown_0_;
    unsigned char unknown_2_[0xc];
    unsigned char unknown_e_0_ : 2;
    unsigned char unknown_e_2_ : 4;
    unsigned char unknown_e_6_ : 2;
    unsigned char unknown_f_;
};
struct Struct_02095924_2;
extern "C" struct Struct_02099950* func_02099950(struct Struct_02095924_2* arg0, int arg1);

extern "C" void* func_02033fa0(void* arg0);
extern "C" void* func_02011584(void* arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void* GetPitfallZoneIdAndPosition_020120a0(char* gameState, unsigned int diggerObjectIndex);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);

struct Struct_020340b4;
extern "C" void func_020340b4(struct Struct_020340b4* arg0);

extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" int GetMessageChoice_020457e0(void* window);

struct TextureVRAMArea_0203d028;

struct EffectManager_02057de0_2;
extern "C" void* GetEffectManager_02057924(void);
extern "C" int LoadEffectResource_02057de0(struct EffectManager_02057de0_2* effectManager, int effectId, SafeAllocator* allocator, int fileData, int fileSize);
extern "C" int PlayEffect_02057fb4(void* effectManager, int effectId, void* params);

struct Vector3i;

extern "C" void* FindActionData_02079e2c(char* actionTables, int actionId);

struct PartyMember_02048350_2;
extern "C" int SpendMP_02048350(struct PartyMember_02048350_2* member, int mpCost);

extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);

struct Struct_ov010_02184354 { short x_0_; short y_2_; short z_4_; };
extern "C" void SendPitfallEvent_ov017_021d360c(int eventKind, unsigned char diggerObjectIndex, int zoneIdOrObjectIndex, struct Struct_ov010_02184354 pitPosition);

struct Struct_ov010_02184354_2 {
    unsigned short currentZoneID_0_;
    unsigned char unknown_2_[6];
    struct Struct_ov010_02184354_3* pMapRecord_8_;
};
struct Struct_ov010_02184354_3 {
    unsigned char unknown_0_[0xc];
    unsigned char zoneType_c_0_ : 4;
    unsigned char unknown_c_4_ : 4;
    unsigned char unknown_d_;
    unsigned char unknown_e_0_ : 6;
    unsigned char isPitfallAllowed_e_6_ : 1;
    unsigned char unknown_e_7_ : 1;
};

struct Struct_ov010_02184354_4 {
    unsigned char unknown_0_[0xc];
    unsigned char partyMemberIndex_c_;
};
extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0(void);

struct Struct_ov010_02184354_5 {
    unsigned char unknown_0_[8];
    unsigned int mpCost_8_0_ : 8;
    unsigned int unknown_9_0_ : 24;
};

struct Struct_ov010_02184354_6 { int x_0_; int y_4_; int z_8_; };

struct Struct_ov010_02184354_7 {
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
    int velocityX_20_; int velocityY_24_; int velocityZ_28_;
    int positionX_2c_; int positionY_30_; int positionZ_34_;
    int rotationX_38_; int rotationY_3c_; int rotationZ_40_;
    int scaleX_44_; int scaleY_48_; int scaleZ_4c_;
};

struct Struct_ov010_02184354_8 {
    unsigned char step_0_;
    unsigned char isDiggingAllowed_1_;
    unsigned short waitCount_2_;
    int loadTaskId_4_;
    int effectObjectIndex_8_;
    struct StringList_020727d8 stringList_c_;
    SafeAllocator allocator_14_;
};

// USA: UpdatePitfallTask_ov010_02184354
extern "C" ARM int UpdatePitfallTask_ov010_02184354(struct Struct_ov010_02184354_8* taskData) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    MessageWindow_02021b84* messageWindow = GetMessageWindow_020421a0();
    GameState* gameState = GameState::GetInstance();
    GameObject* member;
    struct Struct_ov010_02184354_2* zone;
#if defined(jpn)
    struct Struct_ov010_02184354_4* task = *(Struct_ov010_02184354_4**)((char*)GetGameResources() + 0x3988);
#else
    struct Struct_ov010_02184354_4* task = *(Struct_ov010_02184354_4**)((char*)GetGameResources() + 0x3ba8);
#endif
    member = gameState->GetPartyMemberByIndex(task->partyMemberIndex_c_);
    GameObject* object = gameState->GetPartyMemberByIndex(GetOwnPartyLeaderObjectIndex_020100b0(gameState));
    void* wireless = func_0202ae18();
    void* gameResources = GetGameResources();
    zone = (struct Struct_ov010_02184354_2*)GetZone3D_02012fe4();
#if defined(jpn)
    char formattedText[200];
#endif

    if (member == NULL || object == NULL) {
        EndPitfallTask_ov010_021842d8((struct Struct_ov010_021842d8*)taskData);
        return 1;
    }

    unsigned char step = taskData->step_0_;
    if (step == 0) {
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)object, 1);
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x7800);
        if (bufferStart == NULL) {
            EndPitfallTask_ov010_021842d8((struct Struct_ov010_021842d8*)taskData);
            return 1;
        }
        taskData->allocator_14_.CreateTypeA(bufferStart, 0x7800);
#if defined(jpn)
        taskData->loadTaskId_4_ = loader->QueueLoadFile(data_ov010_02184a80, NULL);
#else
        taskData->loadTaskId_4_ = loader->QueueLoadFileInGP2(data_ov010_02184a80, data_ov010_02184a95, NULL);
#endif
        taskData->step_0_ = 1;
    } else if (step == 1) {
        if (loader->GetTaskStatus(taskData->loadTaskId_4_) == 0) return 0;
        if (loader->GetDetailedTaskStatus(taskData->loadTaskId_4_) != 2) {
            EndPitfallTask_ov010_021842d8((struct Struct_ov010_021842d8*)taskData);
            return 1;
        }
        void* scriptData;
        unsigned int scriptSize;
        loader->GetLoadedFileByID(taskData->loadTaskId_4_, &scriptData, &scriptSize);
        ResetStringList_020727d8(&taskData->stringList_c_);
        LoadStringList_020728ac(&taskData->stringList_c_, &taskData->allocator_14_, scriptData, scriptSize, 0, 0, 0);
        loader->RemoveTask(taskData->loadTaskId_4_);

        unsigned short* pit = (unsigned short*)GetPitfallZoneIdAndPosition_020120a0((char*)gameState, GetProtagonistObjectIndex_020100a8(gameState));
        if (pit == NULL) {
            EndPitfallTask_ov010_021842d8((struct Struct_ov010_021842d8*)taskData);
            return 1;
        }
        struct Struct_ov010_02184354_3* currentMap = zone->pMapRecord_8_;
        if (currentMap == NULL) {
            EndPitfallTask_ov010_021842d8((struct Struct_ov010_021842d8*)taskData);
            return 1;
        }

        unsigned char isDiggingAllowed = 1;
        taskData->isDiggingAllowed_1_ = isDiggingAllowed;
        if (currentMap->zoneType_c_0_ == 0) {
            void* groundAttributes = func_02033fa0(member);
            if (groundAttributes != NULL) {
                struct Struct_02095924_2* mapList = (struct Struct_02095924_2*)func_02011584(gameState);
                struct Struct_02099950* zoneMap = func_02099950(mapList,
                    GetBattleZoneId_0204bd7c((struct GroundAttributes_0204bd7c*)groundAttributes));
                if (zoneMap != NULL) {
                    if (zoneMap->unknown_e_2_ != 0) taskData->isDiggingAllowed_1_ = 0;
                }
            }
        } else {
            struct Struct_ov010_02184354_3* currentMap = zone->pMapRecord_8_;
            if (currentMap != NULL) {
                if (currentMap->isPitfallAllowed_e_6_ == 0) isDiggingAllowed = 0;
                taskData->isDiggingAllowed_1_ = isDiggingAllowed;
            }
        }

        int stringId;
        if (taskData->isDiggingAllowed_1_ == 0) {
            taskData->step_0_ = 3;
            stringId = 2;
        } else if (*pit != 0) {
            taskData->step_0_ = 2;
            stringId = 1;
        } else {
            stringId = 0;
            taskData->step_0_ = 4;
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x64, stringId);
        }

        void* text = FindStringInList_02072a68((struct StringList_02072a68_2*)&taskData->stringList_c_, (short)stringId);
#if defined(jpn)
        sprintf(formattedText, (const char*)text, *(char**)((char*)member + 0x134));
        StartMessage_0204500c(messageWindow, formattedText, 0);
        messageWindow->isOpen_998_ = 1;
#else
        struct Struct_ov010_02184354_6 noun;
        InitPartyMemberNoun_020e4bf4(&noun, task->partyMemberIndex_c_);
        ClearMessageParams_02046380(messageWindow);
        *(void**)messageWindow = &noun;
        StartMessage_0204500c(messageWindow, (const char*)text, 0, 0xe3);
        messageWindow->isOpen_998_ = 1;
#endif
    } else if (step == 2) {
#if defined(jpn)
        if (messageWindow->isOpen_998_ != 0) return 0;
#else
        if (messageWindow->isOpen_998_ != 0) return 0;
#endif
        if (GetMessageChoice_020457e0(messageWindow) == 0) {
            void* text = FindStringInList_02072a68((struct StringList_02072a68_2*)&taskData->stringList_c_, 0);
#if defined(jpn)
            sprintf(formattedText, (const char*)text, *(char**)((char*)member + 0x134));
            StartMessage_0204500c(messageWindow, formattedText, 0);
            messageWindow->isOpen_998_ = 1;
#else
            struct Struct_ov010_02184354_6 noun;
            InitPartyMemberNoun_020e4bf4(&noun, task->partyMemberIndex_c_);
            ClearMessageParams_02046380(messageWindow);
            *(void**)messageWindow = &noun;
            StartMessage_0204500c(messageWindow, (const char*)text, 0, 0xe3);
            messageWindow->isOpen_998_ = 1;
#endif
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x64, 0);
            unsigned short* pit = (unsigned short*)GetPitfallZoneIdAndPosition_020120a0((char*)gameState, GetProtagonistObjectIndex_020100a8(gameState));
            if (pit != NULL) *pit = 0;
            taskData->step_0_ = 4;
        } else {
            EndPitfallTask_ov010_021842d8((struct Struct_ov010_021842d8*)taskData);
            return 1;
        }
    } else if (step == 4) {
        taskData->loadTaskId_4_ = loader->QueueLoadFile(data_ov010_02184aa6, NULL);
        taskData->step_0_ = 5;
        taskData->waitCount_2_ = 0;
    } else if (step == 5) {
        if (loader->GetTaskStatus(taskData->loadTaskId_4_) == 0) return 0;
        if (loader->GetDetailedTaskStatus(taskData->loadTaskId_4_) != 2) {
            EndPitfallTask_ov010_021842d8((struct Struct_ov010_021842d8*)taskData);
            return 1;
        }
        if (taskData->waitCount_2_ < 0xf) {
            taskData->waitCount_2_ = taskData->waitCount_2_ + 1;
            return 0;
        }
        LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, 0x74, 0x74);
        PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, 0, 0);

        void* fileData;
        unsigned int fileSize;
        loader->GetLoadedFileByID(taskData->loadTaskId_4_, &fileData, &fileSize);

#if defined(jpn)
        char* arenaRegion = (char*)gameResources + 0x27c;
#else
        char* arenaRegion = (char*)gameResources + 0x2cc;
#endif
        struct Struct_ov010_02184354_6 position = *(struct Struct_ov010_02184354_6*)((char*)member + 0x44);
        ((TextureArena*)((struct TextureVRAMArea_0203d028*)(arenaRegion + 0xc40)))->Reset();
        ((TextureArena*)(arenaRegion + 0xc40))->Restore();
        void* effectManager = GetEffectManager_02057924();
        LoadEffectResource_02057de0((struct EffectManager_02057de0_2*)effectManager, 0x11, &taskData->allocator_14_,
                                      (int)fileData, (int)fileSize);
        ((TextureArena*)(arenaRegion + 0xc40))->Save();

        struct Struct_ov010_02184354_6 scale;
        scale.x_0_ = 0x10a;
        scale.y_4_ = 0x10a;
        scale.z_8_ = 0x10a;

        struct Struct_ov010_02184354_7 params;
        params.animName_0_ = 0;
        params.animationFlags_10_ = 1;
        params.startDelay_12_ = 0;
        params.parentObjectIndex_14_ = -1;
        params.parentBoneIndex_16_ = -1;
        params.lifetime_18_ = -1;
        params.soundEffectIndex_1a_ = -1;
        params.soundEffectTime_1c_ = -0x1000;
        params.velocityX_20_ = 0;
        params.velocityY_24_ = 0;
        params.velocityZ_28_ = 0;
        params.positionX_2c_ = 0;
        params.positionY_30_ = 0;
        params.positionZ_34_ = 0;
        params.rotationX_38_ = 0;
        params.rotationY_3c_ = 0;
        params.rotationZ_40_ = 0;
        params.scaleX_44_ = 0x1000;
        params.scaleY_48_ = 0x1000;
        params.scaleZ_4c_ = 0x1000;
        params.isFixedView_11_0_ = 0;
        params.isViewRelative_11_1_ = 0;
        params.isClipped_11_2_ = 1;
        params.isLoopDisabled_11_3_ = 0;
        params.isLifetimeOverridden_11_4_ = 0;
        params.isKeptAlive_11_5_ = 0;
        params.isWrappedWithShip_11_6_ = 0;
        params.isWrappedWithStarflight_11_7_ = 0;

        *(Vector3i*)&params.positionX_2c_ = *(Vector3i const*)&position.x_0_;
        *(Vector3i*)&params.scaleX_44_ = *(Vector3i const*)&scale.x_0_;
        taskData->effectObjectIndex_8_ = PlayEffect_02057fb4(effectManager, 0x11, &params);

        struct Struct_ov010_02184354 pitPosition;
        pitPosition.x_0_ = (short)(position.x_0_ >> 4);
        pitPosition.y_2_ = (short)(position.y_4_ >> 4);
        pitPosition.z_4_ = (short)(position.z_8_ >> 4);

        if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
            unsigned short* pit = (unsigned short*)GetPitfallZoneIdAndPosition_020120a0((char*)gameState, GetProtagonistObjectIndex_020100a8(gameState));
            if (pit != NULL) {
                pit[0] = zone->currentZoneID_0_;
                pit[1] = pitPosition.x_0_;
                pit[2] = pitPosition.y_2_;
                pit[3] = pitPosition.z_4_;
            }
        }

        struct Struct_ov010_02184354_5* actionData =
            (struct Struct_ov010_02184354_5*)FindActionData_02079e2c((char*)GetActionTables_020797dc(), 0xd2);
        if (actionData != NULL) {
            SpendMP_02048350((struct PartyMember_02048350_2*)member, actionData->mpCost_8_0_);
        }
        GameObject* currentLeader = gameState->GetUnknownGameObject();
        if (currentLeader != NULL) {
            func_020340b4((struct Struct_020340b4*)currentLeader);
        }
        SendPitfallEvent_ov017_021d360c(0, GetProtagonistObjectIndex_020100a8(gameState), zone->currentZoneID_0_, pitPosition);
        taskData->step_0_ = 3;
    } else if (step == 3) {
        GameState* gameState = GameState::GetInstance();
        int isFinished = 0;
        if (taskData->isDiggingAllowed_1_ != 0) {
#if defined(jpn)
            if (gameState->GetGameObjectByIndex(taskData->effectObjectIndex_8_) == NULL && messageWindow->isOpen_998_ == 0) {
#else
            if (gameState->GetGameObjectByIndex(taskData->effectObjectIndex_8_) == NULL && messageWindow->isOpen_998_ == 0) {
#endif
                isFinished = 1;
            }
        } else {
#if defined(jpn)
            if (messageWindow->isOpen_998_ == 0) isFinished = 1;
#else
            if (messageWindow->isOpen_998_ == 0) isFinished = 1;
#endif
        }
        if (isFinished != 0) {
            EndPitfallTask_ov010_021842d8((struct Struct_ov010_021842d8*)taskData);
            UnloadExtraSoundSet_0205ebec(&gSoundEffectManager_02108760);
            return 1;
        }
    }
    return 0;
}
