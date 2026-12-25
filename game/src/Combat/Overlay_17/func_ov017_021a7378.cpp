#include <globaldefs.h>
#include "Resource/MessageSystem.h"
#if defined(jpn)
enum { Enum_ov017_021a7378_5120 = 0x1000 };
#else
enum { Enum_ov017_021a7378_5120 = 0x1400 };
#endif
#include "Resource/FontBankLoader.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Matrix.h"
#include "NitroSDK/Graphics.h"
#include "Combat/Main/CopyRecord0200fbb4.h"
#include "Resource/GameResources.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02033fa0 func_02033ad8
#endif

struct Struct_ov000_0217964c_3 {
#if defined(jpn)
    char unknown_0_[0x868];
#else
    char unknown1_0_[0x998];
#endif
    int isOpen_998_;
    char unknown_99c_[0x9a0 - 0x99c];
    int messageState_9a0_;
#if defined(jpn)
    char unknown_874_[0x17de - 0x874];
#else
    char unknown_9a4_[0x19ae - 0x9a4];
#endif
    unsigned char nextPageMarkerCounter_19ae_;
    char unknown_19af_[0x19b2 - 0x19af];
    unsigned char hasTextSound_19b2_;
};

struct Struct_ov017_021a7378_4 {
#if defined(jpn)
    char unknown_0_[0x27f8];
#else
    char unknown1_0_[0x27b8];
#endif
    Vector3i starflightPosition_27b8_;
    char unknown_27c4_[0x27d0 - 0x27c4];
    unsigned char starflightDepartureCount_27d0_;
};

struct Struct_ov001_02158ae4_3 {
    char unknown_0_[0x44];
    Vector3i position_44_;
    char unknown_50_[0x13c - 0x50];
    int flightPhase_13c_;
};

struct Struct_ov017_021a7378 {
    unsigned short zoneId_0_;
    unsigned char isZoneChangeRequested_2_;
    unsigned char unknown_3_[2];
    unsigned char isDestinationKept_5_;
    unsigned char unknown_6_;
    unsigned char hasPosition_7_;
    unsigned char unknown_8_[0x10 - 0x8];
    int positionX_10_;
    int positionY_14_;
    int positionZ_18_;
    unsigned short rotationY_1c_;
    unsigned char unknown_1e_[0x61 - 0x1e];
    unsigned char isStarflightArrival_61_;
};

struct Queue_0201bdac_2;
struct QueueNode_0201bdac;

struct Struct_ov017_021a7378_2 {
    char unknown_0_[4];
    unsigned short messageNumbers_4_;
};

struct Struct_0201099c_3;
struct Struct_0200ffd0;
struct TimedMessageQueue_020d7aa0_2;
struct Struct_0204bef4;
struct QuestManager_0205faf4_7;

struct Struct_ov017_021a7378_3 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[0x8 - 0x2];
    int step_8_;
    int isDisembarkPrompt_c_;
    int descentCount_10_;
    int unknown_14_;
    int stopId_18_;
    unsigned int savedMainScreenLayers_1c_;
    int loadTaskId_20_;
#if defined(jpn)
    unsigned char choiceList_24_[0x1ec - 0x24];
#else
    unsigned char choiceList_24_[0x25c - 0x24];
#endif
    SafeAllocator allocator_25c_;
    char stringList_270_[0x10];
};

extern "C" unsigned char* GetFollowCamera_020100f8(char* gameState);
extern "C" Struct_ov000_0217964c_3* GetMessageWindow_020421a0();
extern "C" Struct_ov017_021a7378_4* GetZone3D_02012fe4(void);
extern "C" Struct_ov001_02158ae4_3* GetStarflight_0200ffd0(Struct_0200ffd0* gameState);
extern "C" void UpdateChoiceList_0205c904(unsigned char* choiceList, int ticks);
extern "C" void* GetTimedMessageQueue_020d7a50(void);
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2* queue);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void DisableStarflightControl_020ae38c(unsigned char* starflight);
extern "C" void EnableStarflightControl_020ae380(unsigned char* starflight);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" int GetMessageChoice_020457e0(Struct_ov000_0217964c_3* window);
extern "C" Struct_ov017_021a7378* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void InitZoneEntry_02070378(char* zoneEntry);
extern "C" void* func_02033fa0(void* arg0);
extern "C" int CanDisembark_0204bedc(unsigned short* groundAttributes);
extern "C" int GetFieldZoneId_0204bef4(Struct_0204bef4* groundAttributes);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char* task, int isFullReset);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" void QueueArrivalEffectTask_ov017_021a65c4(void* gameResources, unsigned char arrivalKind, int isBattleManagerKept);
extern "C" void ResetEventTask_ov017_021baedc(QueueNode_0201bdac* node, int isRestart);
extern "C" void SetStarflightStop_ov017_021d1c2c(unsigned char starflightStop, unsigned short arg1);
extern "C" void SendStarflightDestination_ov017_021d1dc0(unsigned short, int, int*, int, int);
extern "C" void* GetQuestManager_02094d6c(void);
extern "C" Struct_ov017_021a7378_2* FindAcceptedQuest_02096134(QuestManager_0205faf4_7* questManager, int questId);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void func_0205ce50(unsigned char* arg0);
extern "C" void ReleaseStarflightPromptTask_ov017_021a79f0(Struct_ov017_021a7378_3* task);

extern AllocatorUnion gMainHeap_02114e20;
#if defined(jpn)
extern const char data_ov017_021d7bd4[];
#else
extern const char data_ov017_021d7798[];
extern const char data_ov017_021d77b2[];
#endif

// USA: UpdateStarflightPromptTask_ov017_021a7378
// JPN: func_ov017_021a7d20
extern "C" ARM void UpdateStarflightPromptTask_ov017_021a7378(Struct_ov017_021a7378_3* task, int queue) {
    GameState* gameState = GameState::GetInstance();
    unsigned char* followCamera = GetFollowCamera_020100f8((char*)gameState);
    Struct_ov000_0217964c_3* messageWindow = GetMessageWindow_020421a0();
    Struct_ov017_021a7378_4* zone = GetZone3D_02012fe4();
    Struct_ov001_02158ae4_3* starflight = GetStarflight_0200ffd0((Struct_0200ffd0*)gameState);
    UpdateChoiceList_0205c904(task->choiceList_24_, gameState->GetTickCount());

    if (task->step_8_ == 0) {
        ClearTimedMessageQueue_020d7aa0((TimedMessageQueue_020d7aa0_2*)GetTimedMessageQueue_020d7a50());
        task->savedMainScreenLayers_1c_ = (DISPCNT & 0x1f00) >> 8;
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1100;
        ReleaseFileTablesForSpace_020a0cc4(Enum_ov017_021a7378_5120);
        DisableStarflightControl_020ae38c((unsigned char*)GetStarflight_0200ffd0((Struct_0200ffd0*)gameState));
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        RequestSingleFontLoad_02094b30(fontLoader, 0x205, 0);
        if (UpdateFontLoad_02094b4c(fontLoader)) {
#if defined(jpn)
            task->loadTaskId_20_ = BackgroundLoader::GetInstance()->QueueLoadFile(data_ov017_021d7bd4, NULL);
#else
            task->loadTaskId_20_ = BackgroundLoader::GetInstance()->QueueLoadFileInGP2(data_ov017_021d7798, data_ov017_021d77b2, NULL);
#endif
            task->allocator_25c_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, Enum_ov017_021a7378_5120), Enum_ov017_021a7378_5120);
            task->step_8_ = 1;
        }
    } else if (task->step_8_ == 1) {
        BackgroundLoader* loader = BackgroundLoader::GetInstance();
        if (loader->GetTaskStatus(task->loadTaskId_20_)) {
            void* fileData;
            unsigned int fileSize;
            loader->GetLoadedFileByID(task->loadTaskId_20_, &fileData, &fileSize);
            task->allocator_25c_.Reset();
            ((StringList*)(task->stringList_270_))->LoadFromMemory((SafeAllocator*)(&task->allocator_25c_), (const void*)(fileData), fileSize);
            loader->RemoveTask(task->loadTaskId_20_);
            task->loadTaskId_20_ = -1;
            if (task->isDisembarkPrompt_c_ == 0) {
#if defined(jpn)
                StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)task->stringList_270_))->GetString(0x23)), 0);
#else
                StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)task->stringList_270_))->GetString(0x23)), 0, 0xe3);
#endif
                task->step_8_ = 0xc8;
            } else {
#if defined(jpn)
                StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)task->stringList_270_))->GetString(0x24)), 0);
#else
                StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)task->stringList_270_))->GetString(0x24)), 0, 0xe3);
#endif
                task->step_8_ = 0x12c;
            }
            messageWindow->hasTextSound_19b2_ = 0;
            messageWindow->isOpen_998_ = 1;
            SetCameraFlags_020a28a0(followCamera, 2);
        }
    } else if (task->step_8_ == 0xc8) {
        if (messageWindow->messageState_9a0_ == 0) {
            ClearCameraFlags_020a28b0(followCamera, 2);
            if (GetMessageChoice_020457e0(messageWindow) == 0) {
                Struct_ov017_021a7378* carriageEntry = GetZoneEntry_0200fd0c(gameState);
                InitZoneEntry_02070378((char*)carriageEntry);
                carriageEntry->isZoneChangeRequested_2_ = 1;
                carriageEntry->hasPosition_7_ = 1;
                carriageEntry->isDestinationKept_5_ = 1;
                carriageEntry->zoneId_0_ = 0x1901;
                carriageEntry->rotationY_1c_ = 0x25c2;
                carriageEntry->positionX_10_ = 0x3800;
                carriageEntry->positionY_14_ = 0x999;
                carriageEntry->positionZ_18_ = -0x3800;
                task->step_8_ = 0x64;
                UpdateStarflightPromptTask_ov017_021a7378(task, queue);
            } else {
                task->step_8_ = 0x64;
                UpdateStarflightPromptTask_ov017_021a7378(task, queue);
            }
        }
    } else if (task->step_8_ == 0x12c) {
        if (messageWindow->messageState_9a0_ == 0) {
            ClearCameraFlags_020a28b0(followCamera, 2);
            if (GetMessageChoice_020457e0(messageWindow) == 0) {
                void* landingGroundAttributes = func_02033fa0(starflight);
                if (landingGroundAttributes != NULL && CanDisembark_0204bedc((unsigned short*)landingGroundAttributes)) {
                    task->stopId_18_ = 0;
                    task->step_8_ = 0x62;
                    starflight->flightPhase_13c_ = 1;
                    UpdateStarflightPromptTask_ov017_021a7378(task, queue);
                } else {
                    messageWindow->isOpen_998_ = 1;
#if defined(jpn)
                    StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)task->stringList_270_))->GetString(0x26)), 0);
#else
                    StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)task->stringList_270_))->GetString(0x26)), 0, 0xe3);
#endif
                    task->step_8_ = 0x12d;
                    SetCameraFlags_020a28a0(followCamera, 2);
                }
            } else {
                messageWindow->isOpen_998_ = 1;
#if defined(jpn)
                StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)task->stringList_270_))->GetString(0x25)), 0);
#else
                StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)task->stringList_270_))->GetString(0x25)), 0, 0xe3);
#endif
                task->step_8_ = 0x12d;
                SetCameraFlags_020a28a0(followCamera, 2);
            }
        }
    } else if (task->step_8_ == 0x12d) {
        if (messageWindow->messageState_9a0_ == 0) {
            ClearCameraFlags_020a28b0(followCamera, 2);
            if (GetMessageChoice_020457e0(messageWindow) == 0) {
                task->stopId_18_ = 3;
                starflight->flightPhase_13c_ = 2;
                task->step_8_ = 0x63;
            } else {
                task->step_8_ = 0x64;
                UpdateStarflightPromptTask_ov017_021a7378(task, queue);
            }
        }
    } else if (task->step_8_ == 0x62) {
        if (++task->descentCount_10_ > 0xf) {
            task->step_8_ = 0x63;
        }
    } else if (task->step_8_ == 0x63) {
        GameResources* gameResources = GetGameResources();
        Struct_ov017_021a7378* zoneEntry;
        Queue_0201bdac_2* taskQueue = (Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0];
        QueueNode_0201bdac* eventTask = (QueueNode_0201bdac*)gameResources->unknown_ptr_array_371c[6];
        zoneEntry = GetZoneEntry_0200fd0c(gameState);
        InitZoneEntry_02070378((char*)zoneEntry);
        zoneEntry->hasPosition_7_ = 1;
        void* groundAttributes = func_02033fa0(starflight);
        switch (task->stopId_18_) {
        case 0: {
            zoneEntry->isStarflightArrival_61_ = 1;
            zoneEntry->zoneId_0_ = GetFieldZoneId_0204bef4((Struct_0204bef4*)groundAttributes);
            zoneEntry->rotationY_1c_ = 0;
            zoneEntry->positionX_10_ = 0x100000;
            zoneEntry->positionY_14_ = 0;
            zoneEntry->positionZ_18_ = 0x100000;
            zone->starflightPosition_27b8_ = starflight->position_44_;
            SetZoneEntry_0200fcfc(gameState, zoneEntry);
            QueueNode_0201bdac* zoneLoadTask = (QueueNode_0201bdac*)gameResources->unknown_ptr_array_36fc[4];
            ResetZoneLoadTask_ov017_0219e310((unsigned char*)zoneLoadTask, 0);
            AppendToQueue_020469b4(taskQueue, zoneLoadTask);
            QueueArrivalEffectTask_ov017_021a65c4(gameResources, 1, 0);
            break;
        }
        case 3:
            starflight->flightPhase_13c_ = 2;
            ResetEventTask_ov017_021baedc(eventTask, 1);
            *(unsigned short*)((char*)eventTask + 8) = 0x7346;
            AppendToQueue_020469b4(taskQueue, eventTask);
            break;
        }
        Vector3i position;
        if (task->stopId_18_ == 3) {
            SetStarflightStop_ov017_021d1c2c(3, 0);
            SendStarflightDestination_ov017_021d1dc0(3, 0, (int*)&position, 0x7346, 0);
        } else {
            position = starflight->position_44_;
            SetStarflightStop_ov017_021d1c2c(0, 0);
            SendStarflightDestination_ov017_021d1dc0(0, zoneEntry->zoneId_0_, (int*)&position, 0, 0);
        }
        if (zone->starflightDepartureCount_27d0_ < 0xff) {
            zone->starflightDepartureCount_27d0_++;
        }
        Struct_ov017_021a7378_2* quest = FindAcceptedQuest_02096134((QuestManager_0205faf4_7*)GetQuestManager_02094d6c(), 0xbc);
        if (quest != NULL && quest->messageNumbers_4_ < 10) {
            quest->messageNumbers_4_++;
        }
        task->step_8_ = 0x64;
        ResetMessageWindow_02043204((char*)messageWindow);
    } else if (task->step_8_ == 0x64) {
        messageWindow->nextPageMarkerCounter_19ae_ = 0;
        if (messageWindow->messageState_9a0_ == 0) {
            ResetMessageWindow_02043204((char*)messageWindow);
            func_0205ce50(task->choiceList_24_);
            EnableStarflightControl_020ae380((unsigned char*)GetStarflight_0200ffd0((Struct_0200ffd0*)gameState));
            ReleaseStarflightPromptTask_ov017_021a79f0(task);
            task->isFinished_1_ = 1;
        }
    }
}
