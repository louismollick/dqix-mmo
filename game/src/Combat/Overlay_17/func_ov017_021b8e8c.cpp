#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/GameResources.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define data_ov017_021d7c90 data_ov017_021d846c
#define data_ov017_021d7c95 data_ov017_021d8471
enum {
    Enum_ov017_021b8e8c_2112 = 0x860, Enum_ov017_021b8e8c_4 = 0x10, Enum_ov017_021b8e8c_6200 = 0x1708, Enum_ov017_021b8e8c_92 = 0x28, Enum_ov017_021b8e8c_96 = 0x2c,
    Enum_ov017_021b8e8c_2456 = 0x868, Enum_ov017_021b8e8c_2460 = 0x86c, Enum_ov017_021b8e8c_2464 = 0x870, Enum_ov017_021b8e8c_140 = 0x4c, Enum_ov017_021b8e8c_6578 = 0x17e2,
    Enum_ov017_021b8e8c_2400 = 0x800
};
#else
enum {
    Enum_ov017_021b8e8c_2112 = 0x840, Enum_ov017_021b8e8c_4 = 4, Enum_ov017_021b8e8c_6200 = 0x1838, Enum_ov017_021b8e8c_92 = 0x5c, Enum_ov017_021b8e8c_96 = 0x60,
    Enum_ov017_021b8e8c_2456 = 0x998, Enum_ov017_021b8e8c_2460 = 0x99c, Enum_ov017_021b8e8c_2464 = 0x9a0, Enum_ov017_021b8e8c_140 = 0x8c, Enum_ov017_021b8e8c_6578 = 0x19b2,
    Enum_ov017_021b8e8c_2400 = 0x960
};
#endif

struct Struct_02018300_3;
struct SoundEffectManager_02108760;
struct TimedMessageQueue_020d7aa0_2;
struct Struct_0203de84;
struct NPC_0203de84_2;
struct Struct_02033834_2;
struct Struct_02040a90;
struct Struct_0203ca24;
struct Struct_0203d028_12;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Queue_02038598_5;
struct QuestDisplay_0208b8c4;

struct Struct_ov017_021b8e8c {
    int x_0_;
    int unknown_4_;
    int z_8_;
};

struct Struct_ov017_021b8e8c_2 {
    unsigned short npcId_0_;
    unsigned char unknown_2_;
    unsigned char textSoundType_3_;
};

struct Struct_ov017_021b8e8c_3 {
    unsigned int flags_0_;
    char unknown_4_[0x10];
    Struct_0203ca24* pSprite_14_;
};

struct Struct_ov017_021b8e8c_4 {
    int npcId_0_;
    char unknown_4_[0x10];
    int scriptKey_14_;
    char unknown_18_[0x1c];
};

struct Struct_ov017_021b8e8c_5 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    SafeAllocator allocator_8_;
    SafeAllocator unknown_1c_;
    unsigned char display_30_[0xe4];
    Struct_ov017_021b8e8c_2* pNPCData_114_;
    unsigned char* pBattleRecords_118_;
    int step_11c_;
    int loadTaskId_120_;
    int scriptKey_124_;
    unsigned char isGuestTalk_128_;
    unsigned char isRecordsStateRequested_129_;
    char unknown_12a_[2];
    int npcId_12c_;
    unsigned char isWaitingForReplies_130_;
    char unknown_131_[6];
    unsigned char isDisplayHandedToEventTask_137_;
    unsigned char isEventTaskStarted_138_;
    unsigned char isStartSoundSkipped_139_;
};

extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void EndTalkTask_ov017_021b8d80(Struct_ov017_021b8e8c_5* talkTask);
extern "C" unsigned short* GetZone3D_02012fe4(void);
extern "C" char* GetMessageWindow_020421a0(void);
extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" void* func_0205ec34(void);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" void EnableCameraTurning_020a27ac(void* camera);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void* FindNPCById_0203df78(void* npcManager, int id);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" TimedMessageQueue_020d7aa0_2* GetTimedMessageQueue_020d7a50(void);
extern "C" void ClearTimedMessageQueue_020d7aa0(struct TimedMessageQueue_020d7aa0_2* queue);
extern "C" int IsQuestersRestZone_020981e4(int questersRest, int zoneId);
extern "C" int IsGuestNPCId_02098268(int questersRest, int npcId);
extern "C" Struct_ov017_021b8e8c GetNPCPosition_020406f8(struct NPC_0203de84_2* outPosition);
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);
extern "C" int FindNPCIndexById_0203dfdc(void* npcManager, int id);
extern "C" int func_02040a90(struct Struct_02040a90* arg0);
extern "C" int GetNPCData_02040528(int* npc);
extern "C" void func_0203cedc(struct Struct_0203ca24* arg0, int arg1, int arg2);
extern "C" int GetStoryChapter_0201079c(char* gameState);
extern "C" int GetStoryStep_020107d0(char* gameState);
extern "C" Struct_0203d028_12* func_0209854c(struct Struct_0203d028_12* arg0, int arg1);
extern "C" void ResetBattleRecordsTask_ov017_021a967c(QueueNode_0201bdac* node, int protagonistObjectIndex);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" int GetChapterFileLetter_ov017_0218d2c4(int storyChapter);
extern "C" void DisableCameraTurning_020a27b8(unsigned char* camera);
extern "C" void UpdateBattleRecords_ov008_02184754(void* battleRecords);
extern "C" int func_0206ec1c(int arg0, int arg1, unsigned char* arg2, unsigned int arg3);
extern "C" void func_0206ec64(int arg0, int arg1, unsigned char* arg2, unsigned int arg3);
extern "C" int func_ov017_021ba810(const void* arg0, unsigned int arg1, int arg2, int arg3, int arg4, int arg5, int arg6);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" unsigned char* GetFacilityTags_0206f504(void);
extern "C" void ClearFacilityTags_0206f510(char* facilityTags);
extern "C" int func_0206f550(unsigned char* arg0, char* arg1, char* arg2);
extern "C" int QueueFacilityTask_0206f6cc(unsigned char* facilityTags, int tagIndex);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5* queue, int type);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void AllocateQuestDisplay_0208b8c4(struct QuestDisplay_0208b8c4* display, SafeAllocator* allocator);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2);
#else
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2, int arg3);
#endif
extern "C" void UpdateQuestDisplay_0208bb78(void* display, unsigned int ticks);
extern "C" int RunTrigger_020649b0(void* flagManager, int triggerType, void* triggerResult);
extern "C" void RunDeferredTriggerActions_0206f81c(void* triggerResult);
extern "C" void SetBattleRecordsState_ov008_02184a3c(char* battleRecords, unsigned char state);
extern "C" void func_0208beb4(unsigned char* arg0);
extern "C" void func_ov017_021bd38c(void* arg0, int arg1, int arg2);

extern "C" void __clear(void* arg0, int arg1);

extern char gSoundEffectManager_02108760;
extern char data_ov017_021d7c90;
extern char data_ov017_021d7c95;
extern char data_ov017_021d7cad;
extern AllocatorUnion gMainHeap_02114e20;

// USA: UpdateTalkTask_ov017_021b8e8c
extern "C" ARM void UpdateTalkTask_ov017_021b8e8c(Struct_ov017_021b8e8c_5* talkTask, Queue_02038598_5* queue) {
    if (talkTask->pNPCData_114_ == NULL) {
        talkTask->isFinished_1_ = 1;
        return;
    }

    GameState* gameState = GameState::GetInstance();
    GameResources* resources = GetGameResources();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    unsigned short* zone = GetZone3D_02012fe4();
    char* messageWindow = GetMessageWindow_020421a0();
    void* npcManager = GetNPCManager_0203cf4c();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    void* flagManager = func_0205ec34();
    void* camera;
    unsigned short zoneId = *zone;
    camera = (void*)GetFollowCamera_020100f8((char*)gameState);
    unsigned char* talkCounts = (unsigned char*)resources->unknown_ptr_44c4;

    if (IsLocalWirelessHostDisconnected_ov017_021959b4() != 0) {
        EndTalkTask_ov017_021b8d80(talkTask);
        ResetMessageWindow_02043204(messageWindow);
        CloseMessageWindow_02043124(messageWindow);
        EnableCameraTurning_020a27ac(camera);
        ClearFlags00(resources, 0x2000);
        talkTask->isFinished_1_ = 1;
        return;
    }

    DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);

    switch (talkTask->step_11c_) {
    case 0: {
        if (talkTask->isStartSoundSkipped_139_ == 0) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
        }
        *(short*)((char*)currentLeader + 0xb2) = 0;
        Struct_ov017_021b8e8c leaderPosition = *(Struct_ov017_021b8e8c*)((char*)currentLeader + 0x44);
        Struct_ov017_021b8e8c_3* npc = (Struct_ov017_021b8e8c_3*)FindNPCById_0203df78(npcManager, talkTask->pNPCData_114_->npcId_0_);
        if (npc == NULL) {
            EnablePlayerControl_020397c0(currentLeader);
            if (camera != NULL) {
                EnableCameraTurning_020a27ac(camera);
            }
            talkTask->isFinished_1_ = 1;
            break;
        }
        ClearTimedMessageQueue_020d7aa0(GetTimedMessageQueue_020d7a50());
        talkTask->npcId_12c_ = talkTask->pNPCData_114_->npcId_0_;
        if (IsQuestersRestZone_020981e4((int)((char*)zone + Enum_ov017_021b8e8c_2112), zoneId) &&
            IsGuestNPCId_02098268((int)((char*)zone + Enum_ov017_021b8e8c_2112), talkTask->pNPCData_114_->npcId_0_)) {
            talkTask->isGuestTalk_128_ = 1;
        }
        Struct_ov017_021b8e8c npcPosition = GetNPCPosition_020406f8((NPC_0203de84_2*)npc);
        SetFacing_02033834((Struct_02033834_2*)currentLeader, fix32ReduceAngle0To2Pi(fix32_Atan2(npcPosition.x_0_ - leaderPosition.x_0_, npcPosition.z_8_ - leaderPosition.z_8_)));
        *(int*)(messageWindow + Enum_ov017_021b8e8c_6200) = FindNPCIndexById_0203dfdc(npcManager, talkTask->pNPCData_114_->npcId_0_);
        *(int*)(messageWindow + Enum_ov017_021b8e8c_6200 + 4) = func_02040a90((Struct_02040a90*)npc);
        char* npcData = (char*)GetNPCData_02040528((int*)npc);
        if (npcData != NULL && strstr(npcData + Enum_ov017_021b8e8c_4, &data_ov017_021d7c90) != NULL && !(npc->flags_0_ & 0x4000) &&
            npc->pSprite_14_ != NULL) {
            func_0203cedc(npc->pSprite_14_, 1, 0);
        }
        int storyChapter = GetStoryChapter_0201079c((char*)gameState);
        char areaCode[0xc];
        strcpy(areaCode, *(char**)((char*)zone + 8) + 5);
        areaCode[3] = 0;
        DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        if (talkTask->isGuestTalk_128_ != 0) {
            Queue_0201bdac_2* queueForBattleRecords;
            QueueNode_0201bdac* node = (QueueNode_0201bdac*)resources->unknown_ptr_array_3afc[0x22];
            queueForBattleRecords = (Queue_0201bdac_2*)resources->unknown_ptr_array_36fc[0];
            Struct_0203d028_12* guest = func_0209854c((Struct_0203d028_12*)((char*)zone + Enum_ov017_021b8e8c_2112), *(unsigned short*)npcData);
            ResetBattleRecordsTask_ov017_021a967c(node, -1);
            *(Struct_0203d028_12**)((char*)node + 0x54) = guest;
            AppendToQueue_020469b4(queueForBattleRecords, node);
            talkTask->isFinished_1_ = 1;
            break;
        }
        char gp2[0x50];
        sprintf(gp2, &data_ov017_021d7c95, areaCode, GetChapterFileLetter_ov017_0218d2c4(storyChapter));
        if (camera != NULL) {
            DisableCameraTurning_020a27b8((unsigned char*)camera);
        }
#if defined(jpn)
        talkTask->loadTaskId_120_ = loader->QueueLoadFile(gp2, NULL);
#else
        char innerFile[0x10];
        __clear(innerFile, sizeof(innerFile));
        sprintf(innerFile, &data_ov017_021d7cad, *(unsigned short*)npcData);
        talkTask->loadTaskId_120_ = loader->QueueLoadFileInGP2(gp2, innerFile, NULL);
#endif
        talkTask->step_11c_ = 1;
        break;
    }
    case 1: {
        if (talkTask->isGuestTalk_128_ != 0) {
            UpdateBattleRecords_ov008_02184754(talkTask->pBattleRecords_118_);
        }
        if (loader->GetTaskStatus(talkTask->loadTaskId_120_) == 0) {
            break;
        }
        if (loader->GetDetailedTaskStatus(talkTask->loadTaskId_120_) != 2) {
            loader->RemoveTask(talkTask->loadTaskId_120_);
            talkTask->loadTaskId_120_ = -1;
            EnablePlayerControl_020397c0(currentLeader);
            if (camera != NULL) {
                EnableCameraTurning_020a27ac(camera);
            }
            talkTask->isFinished_1_ = 1;
            ResetMessageWindow_02043204(messageWindow);
            CloseMessageWindow_02043124(messageWindow);
            break;
        }
        void* fileData;
        unsigned int fileSize;
        loader->GetLoadedFileByID(talkTask->loadTaskId_120_, &fileData, &fileSize);
        int storyStep = GetStoryStep_020107d0((char*)gameState);
        unsigned short npcId = talkTask->pNPCData_114_->npcId_0_;
        int talkCount = func_0206ec1c((int)talkCounts, npcId, talkCounts, 0x80);
        int zoneTalkCount = func_0206ec1c((int)talkCounts, npcId, talkCounts + 0x80, 0x80);
        char* text = (char*)func_ov017_021ba810(fileData, fileSize, npcId, storyStep, talkTask->scriptKey_124_, talkCount, zoneTalkCount);
        if (text == NULL) {
            loader->RemoveTask(talkTask->loadTaskId_120_);
            talkTask->loadTaskId_120_ = -1;
            EnablePlayerControl_020397c0(currentLeader);
            if (camera != NULL) {
                EnableCameraTurning_020a27ac(camera);
            }
            talkTask->isFinished_1_ = 1;
            ResetMessageWindow_02043204(messageWindow);
            CloseMessageWindow_02043124(messageWindow);
            break;
        }
        func_0206ec64((int)talkCounts, npcId, talkCounts, 0x80);
        func_0206ec64((int)talkCounts, npcId, talkCounts + 0x80, 0x80);
        *(int*)(messageWindow + Enum_ov017_021b8e8c_2460) = talkTask->pNPCData_114_->textSoundType_3_;
        char* textBuffer = *(char**)(messageWindow + Enum_ov017_021b8e8c_92);
        char* buffer = *(char**)(messageWindow + Enum_ov017_021b8e8c_96);
        memset(textBuffer, 0, Enum_ov017_021b8e8c_2400);
        memset(buffer, 0, Enum_ov017_021b8e8c_2400);
#if defined(jpn)
        Struct_ov017_021b8e8c_2* var31 = talkTask->pNPCData_114_;
        if (strlen(text) + strlen((char*)var31 + 4) >= Enum_ov017_021b8e8c_2400) {
            text[Enum_ov017_021b8e8c_2400 - 1 - strlen((char*)var31 + 4)] = 0;
        }
#else
        if (strlen(text) >= Enum_ov017_021b8e8c_2400) {
            text[Enum_ov017_021b8e8c_2400 - 1] = 0;
        }
#endif
        AppendText_02042058(buffer, text);
        loader->RemoveTask(talkTask->loadTaskId_120_);
        talkTask->loadTaskId_120_ = -1;
        unsigned char* facilityTags = GetFacilityTags_0206f504();
        ClearFacilityTags_0206f510((char*)facilityTags);
        if (func_0206f550(facilityTags, buffer, textBuffer) != 0 && QueueFacilityTask_0206f6cc(facilityTags, 0) == 0) {
            talkTask->step_11c_ = 8;
            RequestFontLoad_02094b34(GetFontLoader_02094a00(), 0x6f, 0x1388, 1, 1);
            break;
        }
        talkTask->step_11c_ = 3;
        break;
    }
    case 8:
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
            if (camera != NULL) {
                EnableCameraTurning_020a27ac(camera);
            }
            if (IsTypeInQueue_02046b60(queue, 0x2b) != 0 && camera != NULL) {
                DisableCameraTurning_020a27b8((unsigned char*)camera);
            }
            talkTask->step_11c_ = -1;
            talkTask->isFinished_1_ = 1;
        }
        break;
    case 3: {
        if (talkTask->isGuestTalk_128_ != 0) {
            UpdateBattleRecords_ov008_02184754(talkTask->pBattleRecords_118_);
        }
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        if (talkTask->isGuestTalk_128_ != 0) {
            ClearLoadedFontSets_02094b40(fontLoader);
            RequestFontLoad_02094b34(fontLoader, 0x6e, 0x1ff, 0, 0);
        } else {
            RequestFontLoad_02094b34(fontLoader, 0x6f, 0x1388, 1, 1);
        }
        talkTask->step_11c_ = 4;
        break;
    }
    case 4:
        if (talkTask->isGuestTalk_128_ != 0) {
            UpdateBattleRecords_ov008_02184754(talkTask->pBattleRecords_118_);
        }
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
            talkTask->step_11c_ = 2;
        }
        break;
    case 2: {
        ReleaseFileTablesForSpace_020a0cc4(0xa000);
        talkTask->allocator_8_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0xa000), 0xa000);
        AllocateQuestDisplay_0208b8c4((QuestDisplay_0208b8c4*)talkTask->display_30_, &talkTask->allocator_8_);
        char* text = *(char**)(messageWindow + Enum_ov017_021b8e8c_92);
        int hasMessageScreenLayers = 1;
        switch (zoneId) {
        case 1:
            if (talkTask->pNPCData_114_->npcId_0_ == 0xc8) {
                hasMessageScreenLayers = 0;
            }
            break;
        case 0xc3b5:
        case 0xc419:
        case 0xc47d:
        case 0xc4e1: {
            unsigned short npcId = talkTask->pNPCData_114_->npcId_0_;
            if (npcId == 0xd0 || npcId == 0x63 || npcId == 0xd3) {
                hasMessageScreenLayers = 0;
            }
            break;
        }
        }
#if defined(jpn)
        StartMessage_0204500c(messageWindow, text, hasMessageScreenLayers);
#else
        StartMessage_0204500c(messageWindow, text, hasMessageScreenLayers, 0xe3);
#endif
        *(int*)(messageWindow + Enum_ov017_021b8e8c_2456) = 1;
        *(unsigned char*)(messageWindow + Enum_ov017_021b8e8c_6578) = 1;
        *(void**)(messageWindow + Enum_ov017_021b8e8c_140) = talkTask->display_30_;
        *(int*)(messageWindow + Enum_ov017_021b8e8c_2460) = talkTask->pNPCData_114_->textSoundType_3_;
        talkTask->step_11c_ = 5;
        UpdateQuestDisplay_0208bb78(talkTask->display_30_, gameState->GetTickCount());
        if (IsTypeInQueue_02046b60((Queue_02038598_5*)resources->unknown_ptr_array_36fc[0], 0x17) == 0) {
            break;
        }
        if (camera != NULL) {
            EnableCameraTurning_020a27ac(camera);
        }
        talkTask->isFinished_1_ = 1;
        EndTalkTask_ov017_021b8d80(talkTask);
        if (FindNPCById_0203df78(npcManager, talkTask->pNPCData_114_->npcId_0_) == NULL) {
            break;
        }
        Struct_ov017_021b8e8c_4 triggerResult;
        triggerResult.npcId_0_ = talkTask->pNPCData_114_->npcId_0_;
        triggerResult.scriptKey_14_ = talkTask->scriptKey_124_;
        if (RunTrigger_020649b0(flagManager, 1, &triggerResult) != 0) {
            RunDeferredTriggerActions_0206f81c(&triggerResult);
        }
        break;
    }
    case 5: {
        if (talkTask->isWaitingForReplies_130_ != 0) {
            break;
        }
        UpdateQuestDisplay_0208bb78(talkTask->display_30_, gameState->GetTickCount());
        if (talkTask->isGuestTalk_128_ != 0) {
            UpdateBattleRecords_ov008_02184754(talkTask->pBattleRecords_118_);
        }
        if (*(int*)(messageWindow + Enum_ov017_021b8e8c_2464) == 3) {
            ResetMessageWindow_02043204(messageWindow);
            CloseMessageWindow_02043124(messageWindow);
        }
        if (*(int*)(messageWindow + Enum_ov017_021b8e8c_2456) != 0) {
            break;
        }
        if (talkTask->isGuestTalk_128_ != 0) {
            if (talkTask->isRecordsStateRequested_129_ == 0) {
                SetBattleRecordsState_ov008_02184a3c((char*)talkTask->pBattleRecords_118_, 0xd);
                talkTask->isRecordsStateRequested_129_++;
                break;
            }
            if (talkTask->pBattleRecords_118_[0xb10] != 0xe) {
                break;
            }
            talkTask->isRecordsStateRequested_129_ = 0;
        }
        Struct_ov017_021b8e8c_3* npc = (Struct_ov017_021b8e8c_3*)FindNPCById_0203df78(npcManager, talkTask->pNPCData_114_->npcId_0_);
        if (npc == NULL) {
            break;
        }
        char* npcData = (char*)GetNPCData_02040528((int*)npc);
        if (npcData != NULL && strstr(npcData + Enum_ov017_021b8e8c_4, &data_ov017_021d7c90) != NULL && !(npc->flags_0_ & 0x4000) &&
            npc->pSprite_14_ != NULL) {
            func_0203cedc(npc->pSprite_14_, 1, 1);
        }
        talkTask->step_11c_ = 6;
        break;
    }
    case 6: {
        if (*(short*)(talkTask->display_30_ + 0xd2) < 0) {
            EnablePlayerControl_020397c0(currentLeader);
            if (camera != NULL) {
                EnableCameraTurning_020a27ac(camera);
            }
            talkTask->isFinished_1_ = 1;
            EndTalkTask_ov017_021b8d80(talkTask);
        } else {
            talkTask->step_11c_ = 7;
        }
        int isEventTaskQueued;
        unsigned char* eventTask = (unsigned char*)resources->unknown_ptr_array_36fc[14];
        isEventTaskQueued = 0;
        if (eventTask[2] != 0) {
            isEventTaskQueued = 1;
        }
        Struct_ov017_021b8e8c_4 triggerResult;
        triggerResult.npcId_0_ = talkTask->pNPCData_114_->npcId_0_;
        triggerResult.scriptKey_14_ = talkTask->scriptKey_124_;
        if (RunTrigger_020649b0(flagManager, 1, &triggerResult) != 0) {
            RunDeferredTriggerActions_0206f81c(&triggerResult);
        }
        if (isEventTaskQueued == 0 && eventTask[2] != 0) {
            talkTask->isEventTaskStarted_138_ = 1;
        }
        break;
    }
    case 7:
        UpdateQuestDisplay_0208bb78(talkTask->display_30_, gameState->GetTickCount());
        if (*(short*)(talkTask->display_30_ + 0xd2) >= 0) {
            if (talkTask->isEventTaskStarted_138_ == 0) {
                func_0208beb4(talkTask->display_30_);
                break;
            }
            func_ov017_021bd38c(resources->unknown_ptr_array_36fc[14], (int)talkTask->display_30_, (int)&talkTask->allocator_8_);
            talkTask->isDisplayHandedToEventTask_137_ = 1;
        }
        EnablePlayerControl_020397c0(currentLeader);
        if (camera != NULL) {
            EnableCameraTurning_020a27ac(camera);
        }
        talkTask->isFinished_1_ = 1;
        EndTalkTask_ov017_021b8d80(talkTask);
        break;
    }
}
