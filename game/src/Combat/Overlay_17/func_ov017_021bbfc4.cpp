#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Filesystem/BackgroundLoader.h>
#include <Graphics/LightingManager.h>
#include <World/Zone3D.h>
#include "World/Zone3DTypes.h"
#include <std_library_functions.h>
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_02033fa0 func_02033ad8
#endif

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif



struct Struct_02013fb4;
struct Struct_020213fc;
struct GroundAttributes_0204bd7c;
struct Struct_02071488 {
    unsigned char unknown_0_, storyStep_1_;
    char unknown_2_[2];
    unsigned char unknown_4_, hasPosition_5_, isSentToGuests_6_, unknown_7_, isQuestEvent_8_;
    char unknown_9_[3];
    unsigned short syncEventId_c_, zoneId_e_;
    char unknown_10_[0x34];
};
struct Struct_ov017_021bbfc4_4 { char unknown_0_[0x1c]; Vector3i position_1c_; short facing_28_; unsigned short eventZoneId_2a_; };
struct Struct_ov017_021bbfc4_5 {
    unsigned char unknown_0_, isFinished_1_;
    char unknown_2_[6];
    unsigned short eventId_8_, state_a_;
    Struct_02071488 eventEntry_c_;
    unsigned short flags_50_;
    short doneFlagOffset_52_;
    Vector3i position_54_;
    short facing_60_;
    char unknown_62_[0x12];
    int loadTaskId_74_;
#if defined(jpn)
    char unknown_78_[0x18];
#else
    char unknown1_78_[0x1c];
#endif
    int savedMusicVolume_94_;
    unsigned char isRestartForced_98_;
    char unknown_99_[3];
    unsigned char isZoneEntryEvent_9c_;
    char unknown_9d_[3];
    Struct_ov017_021bbfc4_4 zoneEntryEvent_a0_;
    char unknown_cc_[0x31];
    unsigned char isChainedEvent_fd_;
    char unknown_fe_[3];
    unsigned char isMainScreenFaded_101_, unknown_102_;
    char unknown_103_[3];
    unsigned char isScriptFinished_106_;
    char unknown_107_[0xf];
    signed char starterMemberIndex_116_;
    char unknown_117_;
    unsigned short syncEventId_118_;
    char unknown_11a_[0x5e];
    unsigned char isStoryReceived_178_0_ : 1;
    unsigned char unknown_178_1_ : 7;
    unsigned char storyChapter_179_, storyStep_17a_, storySubStep_17b_;
    float dayTimer_17c_;
};
struct Struct_ov017_021bbfc4 { char unknown_0_[0x8c]; unsigned char flags_8c_[0x2a6]; unsigned char storyRecordIndex_332_; };
struct Struct_ov017_021bbfc4_2 {
    unsigned short zoneId_0_;
    unsigned char isZoneChangeRequested_2_;
    char unknown_3_[4];
    unsigned char hasPosition_7_;
    char unknown_8_[8];
    Vector3i position_10_;
    short rotationY_1c_;
    char unknown_1e_[2];
    int eventId_20_;
    char unknown_24_[0x3c];
    unsigned char isUnloadCheckSkipped_60_;
    char unknown_61_[0xd];
    unsigned char loadFlags_6e_;
};
#if defined(jpn)
struct Struct_ov017_021bbfc4_3 { char unknown_0_[0x5a4c]; unsigned char unknown_5cac_; char unknown_5a4d_[0x6fb4 - 0x5a4d]; int returnZoneId_71f4_; };
#else
struct Struct_ov017_021bbfc4_3 { char unknown_0_[0x5cac]; unsigned char unknown_5cac_; char unknown_5cad_[0x1547]; int returnZoneId_71f4_; };
#endif
int IsSubBrightnessTransitionActive(GameResources*);
extern "C" int* func_0202ae18();
extern "C" unsigned char* GetFollowCamera_020100f8(char*);
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" void StopGesture_020531f0(GameObject*);
extern "C" void EndEventTask_ov017_021bb27c(Struct_ov017_021bbfc4_5*);
extern "C" void* GetMainBG1CharacterBase();
extern "C" void* GetMainBG1ScreenBase();
extern "C" int FindZoneEntryEvent_0208dc00(Struct_02013fb4*, int, int);
void SetBrightness(GameResources*, int, int);
extern "C" Struct_ov017_021bbfc4_2* GetZoneEntry_0200fd0c(GameState*);
extern "C" void SetSubScreenFadeInHeld_020213fc(Struct_020213fc*, int);
extern "C" void InitZoneEntry_02070378(char*);
extern "C" int func_02071488(Struct_02013fb4*, int, int, Struct_02071488*);
extern "C" unsigned int* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
extern "C" void* func_0205ec34();
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" GroundAttributes_0204bd7c* func_02033fa0(void*);
extern "C" int GetBattleZoneId_0204bd7c(GroundAttributes_0204bd7c*);
extern "C" int IsLocalWirelessGuest_0202c540(int*);
extern "C" int GetStoryChapter_0201079c(char*);
extern "C" int GetStoryStep_020107d0(char*);
extern "C" int GetStorySubStep_02010804(char*);
TimeOfDay ConvertToTimeOfDay(float);
extern "C" void SetStoryChapter_02010774(char*, int);
extern "C" void SetStoryStep_020107a8(char*, int);
extern "C" void SetStorySubStep_020107dc(char*, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int IsNotLocalWirelessGuest_0202c508(int*);
extern "C" void SendFlagManagerChange_ov017_021d0924(int, int, int, unsigned short);
extern "C" void func_ov017_021bc6e0(Struct_ov017_021bbfc4_5*, int, int);
extern "C" int GetMusicVolume_0209c3ac(char*);
extern "C" void SetMusicVolume_0209c2e0(void*, int, int);
void SetMainBrightness(GameResources*, int, int);
extern char gMusicManager_02109bf4[];

// USA: UpdateEventEntryState_ov017_021bbfc4
extern "C" ARM int UpdateEventEntryState_ov017_021bbfc4(Struct_ov017_021bbfc4_5* eventTask) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    GameResources* gameResources = GetGameResources();
    int* wireless = func_0202ae18();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    GetFollowCamera_020100f8((char*)gameState);
    Zone3D* zone = GetZone3D_02012fe4();
    if (IsSubBrightnessTransitionActive(gameResources)) return eventTask->state_a_;
    for (int i = 0; i < 4; ++i) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
        if (partyMember) StopGesture_020531f0(partyMember);
    }
    if (!backgroundLoader->GetTaskStatus(eventTask->loadTaskId_74_)) return eventTask->state_a_;
    if (backgroundLoader->GetDetailedTaskStatus(eventTask->loadTaskId_74_) != BackgroundLoader::TaskStatus_Complete) {
        backgroundLoader->RemoveTask(eventTask->loadTaskId_74_);
        EndEventTask_ov017_021bb27c(eventTask);
        eventTask->isFinished_1_ = 1;
        return eventTask->state_a_;
    }
    for (int i = 0; i < 4; ++i) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
        if (partyMember) StopGesture_020531f0(partyMember);
    }
    void* characterBase = GetMainBG1CharacterBase();
    if (characterBase) memset(characterBase, 0, 0x20);
    void* screenBase = GetMainBG1ScreenBase();
    if (screenBase) memset(screenBase, 0, 0x600);
    void* fileData;
    unsigned int fileSize;
    backgroundLoader->GetLoadedFileByID(eventTask->loadTaskId_74_, &fileData, &fileSize);
    if (eventTask->isZoneEntryEvent_9c_) {
        if (!FindZoneEntryEvent_0208dc00((Struct_02013fb4*)fileData, fileSize, (int)&eventTask->zoneEntryEvent_a0_)) {
            SetBrightness(gameResources, 0, 0x28);
            backgroundLoader->RemoveTask(eventTask->loadTaskId_74_);
            EndEventTask_ov017_021bb27c(eventTask);
            eventTask->isFinished_1_ = 1;
            return eventTask->state_a_;
        }
        memcpy(&eventTask->position_54_, &eventTask->zoneEntryEvent_a0_.position_1c_, 12);
        eventTask->facing_60_ = eventTask->zoneEntryEvent_a0_.facing_28_;
        eventTask->eventEntry_c_.hasPosition_5_ = 1;
        if (eventTask->zoneEntryEvent_a0_.eventZoneId_2a_ != zone->currentZoneID_) {
            backgroundLoader->RemoveTask(eventTask->loadTaskId_74_);
            Struct_ov017_021bbfc4_2* zoneEntry = GetZoneEntry_0200fd0c(gameState);
            SetSubScreenFadeInHeld_020213fc((Struct_020213fc*)gameResources->unknown_ptr_36d0, 1);
            InitZoneEntry_02070378((char*)zoneEntry);
            zoneEntry->zoneId_0_ = eventTask->zoneEntryEvent_a0_.eventZoneId_2a_;
            zoneEntry->isZoneChangeRequested_2_ = 1;
            EndEventTask_ov017_021bb27c(eventTask);
            eventTask->isFinished_1_ = 1;
            return eventTask->state_a_;
        }
    } else if (!func_02071488((Struct_02013fb4*)fileData, fileSize, eventTask->eventId_8_, &eventTask->eventEntry_c_)) {
        SetBrightness(gameResources, 0, 0x28);
        backgroundLoader->RemoveTask(eventTask->loadTaskId_74_);
        EndEventTask_ov017_021bb27c(eventTask);
        eventTask->isFinished_1_ = 1;
        return eventTask->state_a_;
    }
    backgroundLoader->RemoveTask(eventTask->loadTaskId_74_);
    if (eventTask->flags_50_ & 0x100) SetGlobalFlags_020466e4(func_020d6c00(), 1);
    eventTask->syncEventId_118_ = eventTask->eventEntry_c_.syncEventId_c_;
    int isZoneEntryNeeded;
    int isUnloadCheckSkipped;
    int isPositionKept;
    int isEventDone;
    Struct_ov017_021bbfc4* flagManager = (Struct_ov017_021bbfc4*)func_0205ec34();
    if (eventTask->isRestartForced_98_) SetFlag_0206df6c(flagManager, flagManager->flags_8c_, eventTask->doneFlagOffset_52_ + 0x38e, 0);
    isEventDone = 0;
    if (func_0206dfb0((int)flagManager, flagManager->flags_8c_, eventTask->doneFlagOffset_52_ + 0x38e)) isEventDone = 1;
    if (isEventDone) {
        SetBrightness(gameResources, 0, 0x28);
        ((Struct_ov017_021bbfc4_3*)gameState)->returnZoneId_71f4_ = 0;
        EndEventTask_ov017_021bb27c(eventTask);
        eventTask->isFinished_1_ = 1;
        SetSubScreenFadeInHeld_020213fc((Struct_020213fc*)gameResources->unknown_ptr_36d0, 0);
        return eventTask->state_a_;
    }
    isZoneEntryNeeded = 0;
    isUnloadCheckSkipped = 0;
    isPositionKept = 0;
    if (eventTask->isRestartForced_98_) isZoneEntryNeeded = 1;
    if (eventTask->flags_50_ & 0x80) eventTask->eventEntry_c_.zoneId_e_ = GetBattleZoneId_0204bd7c(func_02033fa0(currentLeader));
    if (eventTask->eventEntry_c_.zoneId_e_ != zone->currentZoneID_) isZoneEntryNeeded = 1;
    if (IsLocalWirelessGuest_0202c540(wireless) && eventTask->isStoryReceived_178_0_) {
        if (eventTask->storyChapter_179_ != GetStoryChapter_0201079c((char*)gameState) || eventTask->storyStep_17a_ != GetStoryStep_020107d0((char*)gameState) || eventTask->storySubStep_17b_ != GetStorySubStep_02010804((char*)gameState) || ConvertToTimeOfDay(eventTask->dayTimer_17c_) != gameState->GetTimeOfDay()) {
            SetStoryChapter_02010774((char*)gameState, eventTask->storyChapter_179_);
            SetStoryStep_020107a8((char*)gameState, eventTask->storyStep_17a_);
            SetStorySubStep_020107dc((char*)gameState, eventTask->storySubStep_17b_);
            gameState->SetDayTimer(eventTask->dayTimer_17c_);
            LightingManager* lightingManager = LightingManager::GetInstance();
            lightingManager->dayNightTimer_ = gameState->GetDayTimer();
            lightingManager->timeOfDayIndex_ = gameState->GetTimeOfDay();
            if (!isZoneEntryNeeded) isPositionKept = 1;
            isZoneEntryNeeded = 1;
            isUnloadCheckSkipped = 1;
        }
    }
    int storyStep = GetStoryStep_020107d0((char*)gameState);
    int storyChapter = GetStoryChapter_0201079c((char*)gameState);
    int storyProgress = storyChapter * 1000 + storyStep;
    unsigned int chapter = eventTask->eventEntry_c_.unknown_0_;
    unsigned int entryStep = eventTask->eventEntry_c_.storyStep_1_;
    int entryProgress = chapter * 1000 + entryStep;
    if (!isZoneEntryNeeded && !eventTask->eventEntry_c_.isQuestEvent_8_ && chapter <= 19 && (chapter && entryStep) && storyProgress < entryProgress) {
        SetStoryChapter_02010774((char*)gameState, chapter);
        SetStoryStep_020107a8((char*)gameState, eventTask->eventEntry_c_.storyStep_1_);
        if (IsLocalWirelessOn_0202b7d8(wireless)) {
            if (IsLocalWirelessGuest_0202c540(wireless)) { isPositionKept = isUnloadCheckSkipped = 1; }
        }
        if (IsNotLocalWirelessGuest_0202c508(wireless)) {
            int newChapter = GetStoryChapter_0201079c((char*)gameState);
            int newStep = GetStoryStep_020107d0((char*)gameState);
            int newSubStep = GetStorySubStep_02010804((char*)gameState);
            SendFlagManagerChange_ov017_021d0924(2, flagManager->storyRecordIndex_332_, 0, (unsigned short)((newChapter << 10) | (newStep << 5) | newSubStep));
        }
        isZoneEntryNeeded = 1;
    }
    if (eventTask->isChainedEvent_fd_ || ((Struct_ov017_021bbfc4_3*)gameState)->unknown_5cac_) isUnloadCheckSkipped = 1;
    if (isZoneEntryNeeded) {
        Struct_ov017_021bbfc4_2* zoneEntry = GetZoneEntry_0200fd0c(gameState);
        InitZoneEntry_02070378((char*)zoneEntry);
        zoneEntry->zoneId_0_ = eventTask->eventEntry_c_.zoneId_e_;
        zoneEntry->eventId_20_ = eventTask->eventId_8_;
        zoneEntry->isZoneChangeRequested_2_ = 1;
        if (isPositionKept) {
            GameObject* currentLeader = gameState->GetUnknownGameObject();
            zoneEntry->position_10_ = currentLeader->obj3D_.position_;
            zoneEntry->rotationY_1c_ = currentLeader->obj3D_.rotation_.y;
            zoneEntry->hasPosition_7_ = 1;
        }
        if (TestFlags00(gameResources, 0x1000)) zoneEntry->loadFlags_6e_ |= 9;
        zoneEntry->isUnloadCheckSkipped_60_ = isUnloadCheckSkipped;
        SetSubScreenFadeInHeld_020213fc((Struct_020213fc*)gameResources->unknown_ptr_36d0, 1);
        EndEventTask_ov017_021bb27c(eventTask);
        eventTask->isFinished_1_ = 1;
        return eventTask->state_a_;
    }
    if (IsLocalWirelessOn_0202b7d8(wireless) && eventTask->eventEntry_c_.isSentToGuests_6_ && eventTask->starterMemberIndex_116_ < 0 && IsNotLocalWirelessGuest_0202c508(wireless)) func_ov017_021bc6e0(eventTask, -1, eventTask->flags_50_);
    eventTask->savedMusicVolume_94_ = GetMusicVolume_0209c3ac(gMusicManager_02109bf4);
    if (eventTask->eventEntry_c_.unknown_4_ == 3) SetMusicVolume_0209c2e0(gMusicManager_02109bf4, 0, 0);
    if (((eventTask->flags_50_ & 1) || (eventTask->flags_50_ & 4)) && !eventTask->isChainedEvent_fd_) {
        int brightness = GetBrightness((GameResources*)gameResources, false);
        if (brightness > 0) SetMainBrightness(gameResources, 16, 30);
        else SetMainBrightness(gameResources, -16, 30);
        eventTask->isMainScreenFaded_101_ = 1;
        eventTask->unknown_102_ = 1;
    }
    if (eventTask->isChainedEvent_fd_ && eventTask->isScriptFinished_106_) eventTask->isScriptFinished_106_ = 0;
    eventTask->isChainedEvent_fd_ = 0;
    return TestFlags00(gameResources, 0x1000) ? 13 : 12;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
