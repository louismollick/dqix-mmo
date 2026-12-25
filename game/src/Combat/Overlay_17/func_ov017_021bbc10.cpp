#include <globaldefs.h>
#include "Combat/ActorAction.h"

#include "Combat/Main/BattleList.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "World/Object3D.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define data_ov017_021d7d6c data_ov017_021d8544
#define data_ov017_021d7d9e data_ov017_021d8576
#define data_ov017_021d7db8 data_ov017_021d8590
#define data_ov017_021d7dbb data_ov017_021d8593
#define data_ov017_021d7dbf data_ov017_021d8597
#define data_ov017_021d7de0 data_ov017_021d85b8
#define data_ov017_021d7df9 data_ov017_021d85d1
#endif

struct Queue_02038598_5;
struct Struct_02018300_3;
struct TimedMessageQueue_020d7aa0_2;
struct GameState_02010834;
struct Struct_02033fcc;

struct Struct_ov017_021bbc10 {
    unsigned char unknown_0_[1];
    unsigned char isFinished_1_;
    unsigned char unknown_2_[6];
    unsigned short eventId_8_;
    unsigned short state_a_;
    unsigned char unknown_c_[0x68];
    int loadTaskId_74_;
#if defined(jpn)
    unsigned char unknown_78_[0x20];
#else
    unsigned char unknown1_78_[0x24];
#endif
    unsigned char isZoneEntryEvent_9c_;
    unsigned char unknown_9d_[0xcc - 0x9d];
    unsigned char unknown_cc_;
    unsigned char objectIndex_cd_;
    unsigned char unknown_ce_[0xd0 - 0xce];
    unsigned char unknown_d0_[0x10];
    unsigned char unknown_e0_[0xfd - 0xe0];
    unsigned char isChainedEvent_fd_;
    unsigned char unknown_fe_[1];
    unsigned char unknown_ff_;
};

extern "C" int IsOnLadder_02039d7c(char*);
extern "C" int GetCameraYaw_0202e7f0(void* camera);
extern "C" void* GetFollowCamera_020100f8(char*);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int GetCurrentOverlay_020a1eb0(void);
extern "C" void func_020a1df8(int);
extern "C" unsigned int* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void DisableCameraTurning_020a27b8(unsigned char* camera);
extern "C" void* GetTimedMessageQueue_020d7a50(void);
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2* queue);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void SetPartyMemberFieldAbsence_02053ec8(void*, int);
extern "C" void func_02053ed8(void* arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void GetOwnPartyMemberObjectIndices_02010834(GameState_02010834* gameState, int protagonistObjectIndex, int* outMemberObjectIndices, int* outMemberCount);
extern "C" void PauseMovementUpdate_02033fcc(Struct_02033fcc*);
extern "C" void ResetFollowTrail_02039d24(unsigned char* object);
struct Struct_ov017_021baedc;
extern "C" void func_ov017_021bb088(Struct_ov017_021baedc*);
extern "C" int* GetZoneAndSavedCamera_02010768(void* gameState);
struct SafeAllocator;
extern "C" void ResetScriptAllocators_ov001_0215aa14(SafeAllocator*);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0202ae18(void);
extern "C" ARM int EndEventTask_ov017_021bb27c(Struct_ov017_021bbc10* eventTask);

extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5* queue, int type);
extern "C" int IsQueueEmpty_02046b08(void** queue);
void SetBrightness(GameResources* resources, int brightness, int duration);
char* strstr(const char* arg0, const char* arg1);

extern const char data_ov017_021d7d6c[];
extern const char data_ov017_021d7d9e[];
extern const char data_ov017_021d7db8[];
extern const char data_ov017_021d7dbb[];
extern const char data_ov017_021d7dbf[];
extern const char data_ov017_021d7de0[];
extern const char data_ov017_021d7df9[];

// USA: UpdateEventStartState_ov017_021bbc10
extern "C" ARM int UpdateEventStartState_ov017_021bbc10(Struct_ov017_021bbc10* eventTask) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    unsigned char* camera = (unsigned char*)GetFollowCamera_020100f8((char*)gameState);
    GameResources* gameResources = GetGameResources();
    void* wireless = func_0202ae18();

    if (IsTypeInQueue_02046b60((Queue_02038598_5*)gameResources->unknown_ptr_array_36fc[0], 1)) {
        eventTask->unknown_ff_ = 1;
        eventTask->isFinished_1_ = 1;
        return eventTask->state_a_;
    }
    SetGlobalFlags_020466e4(func_020d6c00(), 0x400e);
    if (gameResources->unknown_4080_ != 0) {
        return eventTask->state_a_;
    }
    LadderAction_02037d10* leaderAction = GetLadderAction_020399a8(currentLeader);
    if (IsOnLadder_02039d7c((char*)currentLeader) != 0 && leaderAction->phase_1_ != 2) {
        return eventTask->state_a_;
    }
    if (eventTask->isChainedEvent_fd_ == 0 && IsQueueEmpty_02046b08((void**)gameResources->unknown_ptr_array_36fc[1]) == 0) {
        return eventTask->state_a_;
    }
    SetFlags00(gameResources, 0x10);
    if (TestFlags00(gameResources, 0x1000) == 0 && GetCurrentOverlay_020a1eb0() != 1) {
        func_020a1df8(1);
    }
    ResetScriptAllocators_ov001_0215aa14((SafeAllocator*)NULL);
    DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
    DisableCameraTurning_020a27b8(camera);
    ClearTimedMessageQueue_020d7aa0((TimedMessageQueue_020d7aa0_2*)GetTimedMessageQueue_020d7a50());
    *(unsigned short*)(camera + 0x21e) = GetCameraYaw_0202e7f0(camera);

    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        char* party = (char*)GetParty_02010828(gameState);
        for (int i = 0; i < *(unsigned char*)(party + 0xf7c); i++) {
            GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, *(unsigned char*)(party + i + 0xf78));
            if (partyMemberBase != NULL) {
                SetPartyMemberFieldAbsence_02053ec8(partyMemberBase, 3);
                func_02053ed8(partyMemberBase);
            }
        }
    }

    int memberCount;
    int memberObjectIndices[4];
    GetOwnPartyMemberObjectIndices_02010834((GameState_02010834*)gameState, GetProtagonistObjectIndex_020100a8(gameState), memberObjectIndices, &memberCount);
    for (int i = 0; i < memberCount; i++) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(memberObjectIndices[i]);
        if (partyMember != NULL) {
            PauseMovementUpdate_02033fcc((Struct_02033fcc*)partyMember);
            if (IsOnLadder_02039d7c((char*)partyMember) == 0 || GetLadderAction_020399a8(partyMember)->phase_1_ != 2) {
                partyMember->obj3D_.MaybeSetRegularAnimation(data_ov017_021d7d6c, 0x10);
            }
            ResetFollowTrail_02039d24((unsigned char*)partyMember);
        }
    }
    GameObject* npcCompanion = gameState->GetPartyMemberByIndex(0xce);
    if (npcCompanion != NULL) {
        ResetFollowTrail_02039d24((unsigned char*)npcCompanion);
    }
    func_ov017_021bb088((Struct_ov017_021baedc*)eventTask->unknown_d0_);
    int* var15 = GetZoneAndSavedCamera_02010768(gameState);
    var15[0] = 0;
    var15[1] = 0;
    loader->AddFence();

    if (eventTask->isZoneEntryEvent_9c_ != 0) {
        eventTask->loadTaskId_74_ = loader->QueueLoadFile(data_ov017_021d7d9e, NULL);
    } else if (eventTask->unknown_cc_ != 0) {
        char* mapRecord = *(char**)((char*)GetZone3D_02012fe4() + 8);
        if (gameState->GetGameObjectByIndex(eventTask->objectIndex_cd_) == NULL || strstr(mapRecord + 5, data_ov017_021d7db8) == NULL ||
            strstr(mapRecord + 5, data_ov017_021d7dbb) == NULL) {
            SetBrightness(gameResources, 0, 0x28);
            EndEventTask_ov017_021bb27c(eventTask);
            eventTask->isFinished_1_ = 1;
            return eventTask->state_a_;
        }
        return 0xc;
    } else {
        unsigned int eventId = eventTask->eventId_8_;
        if (eventId >= 0x5208 && eventId < 0x9c40) {
            eventTask->loadTaskId_74_ = loader->QueueLoadFile(data_ov017_021d7dbf, NULL);
            loader->GetNumQueuedTasks();
        } else if (eventId >= 0x9c40) {
            eventTask->loadTaskId_74_ = loader->QueueLoadFile(data_ov017_021d7de0, NULL);
        } else {
            eventTask->loadTaskId_74_ = loader->QueueLoadFile(data_ov017_021d7df9, NULL);
        }
    }
    return 1;
}
