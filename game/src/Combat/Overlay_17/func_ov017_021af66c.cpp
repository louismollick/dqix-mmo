#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Graphics.h"
#include "Resource/MessageSystem.h"

#if defined(jpn)
#define func_ov017_021b8468 func_ov017_021b8978
#endif

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

#if defined(jpn)
#define data_ov017_021d6aec data_ov017_021d6ee4
#endif

struct Struct_ov017_021af66c_4;
typedef unsigned char (*Type_01ff91ac)(Struct_ov017_021af66c_4* obj);

struct Struct_ov017_021d6aec {
    Type_01ff91ac stepHandlers_0_[13];
};

struct Struct_ov017_021af66c_4 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    unsigned char unknown_2_[6];
    unsigned char isEndRequested_8_;
    unsigned char joinRole_9_;
    unsigned char step_a_;
    unsigned char isJoining_b_;
    unsigned char joiningPlayerIndex_c_;
    unsigned char unknown_d_;
    unsigned char joiningPlayerName_e_[0x1b - 0xe];
    unsigned char playerStates_1b_[0x38 - 0x1b];
    unsigned int savedDisplayFlags_38_;
    int savedBrightness_3c_;
    unsigned short savedClearColor_40_;
    unsigned char isDisplaySaved_42_;
    unsigned char unknown_43_[5];
#if defined(jpn)
    unsigned char choiceList_48_[0x210 - 0x48];
#else
    unsigned char choiceList_48_[0x280 - 0x48];
#endif
    int savedPlaneMask_280_;
    int unknown_284_;
    void* pWorldState_288_;
};

struct Struct_ov017_021af66c {
    unsigned char unknown_0_[2];
    unsigned char isQueued_2_;
#if defined(jpn)
    unsigned char unknown_3_[0xc8 - 3];
#else
    unsigned char unknown1_3_[0xcc - 3];
#endif
    unsigned char unknown_cc_;
    unsigned char objectIndex_cd_;
    unsigned char gender_ce_;
    unsigned char unknown_cf_;
};

struct Struct_ov017_021af66c_2 {
    unsigned char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
};

struct Struct_ov017_021af66c_3 {
    unsigned short currentZoneID_0_;
    unsigned char unknown_2_[6];
    int pMapRecord_8_;
};

struct LocalWireless_0202b2f0;
struct Struct_02018300_3;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Struct_02046968;
struct GlobalFlags_02038598_4;
struct AllocatorUnion;

extern "C" void* func_0202ae18();
extern "C" void EndLocalWirelessSession_ov017_021c37a4();
extern "C" Struct_ov017_021af66c_3* GetZone3D_02012fe4();
extern "C" void ResetEventTask_ov017_021baedc(Struct_ov017_021af66c* node, int isRestart);
extern "C" void func_ov017_021bbae4(Struct_ov017_021af66c* arg0, int arg1, int arg2);
extern "C" void QueueReturnHomeTask_ov017_0219577c(int isWatchersWingsUsed, int isZoneEntryImmediate, int isErrorWindowImmediate);
extern "C" int RemoveDepartedPlayer_ov017_02195658(GameResources* gameResources);
extern "C" void* func_ov017_021b8468(Struct_ov017_021af66c* arg0);
extern "C" void OpenPlayerConnectingWindow_ov017_021afb8c(Struct_ov017_021af66c_4* joinTask, unsigned char* joiningPlayerName);
extern "C" void func_ov017_0218b5c0(int arg0, int arg1);

extern "C" void* func_020d6c00();
extern "C" void* GetNoticeQueue_020936f8();
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void UpdateChoiceList_0205c904(unsigned char* choiceList, int ticks);
extern "C" int IsLocalWirelessPlayerConnected_0202bd34(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" void ClearNoticeQueue_02093a14(char* noticeQueue);
extern "C" void RestartMapDisplay_020dc2d0(int modeOverride);
extern "C" void func_ov000_02163b14(void* arg0, void* arg1);
extern "C" void func_ov000_02163b40(void* arg0);
extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);
extern "C" void func_02046968(Struct_02046968* arg0);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void ApplyPlayerControlRequest_02039830(void* object);
extern "C" void func_0205ce94(unsigned char* arg0);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void SetLoadingIndicator_020daf9c(int isShown, int isFadeWaitSkipped, int isScreenBlanked, int isMainScreenForced);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();

extern Struct_ov017_021d6aec data_ov017_021d6aec;
extern AllocatorUnion gMainHeap_02114e20;

struct Struct_ov017_021af66c_5 {
    char unknown_0_[0xb2];
    unsigned short unknown_b2_;
#if defined(jpn)
    char unknown_b4_[0x144 - 0xb4];
#else
    char unknown1_b4_[0x150 - 0xb4];
#endif
    Struct_ov017_021af66c_2* unknown_150_;
};

// USA: UpdatePlayerJoinTask_ov017_021af66c
extern "C" ARM void UpdatePlayerJoinTask_ov017_021af66c(Struct_ov017_021af66c_4* task, void* queue) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    LocalWireless_0202b2f0* wireless = (LocalWireless_0202b2f0*)func_0202ae18();
    Struct_ov017_021af66c_5* currentLeader = (Struct_ov017_021af66c_5*)gameState->GetUnknownGameObject();
    GlobalFlags_02038598_4* globalFlags = (GlobalFlags_02038598_4*)func_020d6c00();
    char* noticeQueue = (char*)GetNoticeQueue_020936f8();
    Struct_ov017_021af66c* battleManager = static_cast<Struct_ov017_021af66c*>(gameResources->unknown_ptr_3718);
    DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 0);
    currentLeader->unknown_b2_ = 0;
    Struct_ov017_021d6aec stepHandlers = data_ov017_021d6aec;
    if (stepHandlers.stepHandlers_0_[task->step_a_] != 0) {
        int ticks = gameState->GetTickCount();
        if (ticks == 0) {
            ticks = 1;
        }
        UpdateChoiceList_0205c904(task->choiceList_48_, ticks);
        task->step_a_ = stepHandlers.stepHandlers_0_[task->step_a_](task);
    }
    if (task->isEndRequested_8_ != 0) {
        task->isFinished_1_ = 1;
    }
    if (task->joinRole_9_ != 2 && *reinterpret_cast<int*>(reinterpret_cast<char*>(wireless) + 0xfc0) == 0) {
        if (IsLocalWirelessPlayerConnected_0202bd34(wireless, task->joiningPlayerIndex_c_) == 0) {
            task->isFinished_1_ = 1;
        }
    }
    if (gameResources->unknown_42e2_ != 0) {
        if (task->joinRole_9_ == 2) {
            EndLocalWirelessSession_ov017_021c37a4();
            gameResources->unknown_42e3_[0] = 1;
            Struct_ov017_021af66c_3* zone = GetZone3D_02012fe4();
            if (zone->currentZoneID_0_ == 1) {
                SetBrightness(gameResources, 0, 30);
                UnlockAndSetBrightness(gameResources, 0, 30);
            }
            Struct_ov017_021af66c* eventTask = static_cast<Struct_ov017_021af66c*>(gameResources->unknown_ptr_array_371c[6]);
            if (eventTask->isQueued_2_ == 0) {
                ResetEventTask_ov017_021baedc(eventTask, 1);
                func_ov017_021bbae4(eventTask, zone->pMapRecord_8_, 2);
                eventTask->objectIndex_cd_ = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
                eventTask->gender_ce_ = currentLeader->unknown_150_->gender_49c_0_;
                eventTask->unknown_cc_ = 1;
                eventTask->unknown_cf_ = 3;
                AppendToQueue_020469b4((Queue_0201bdac_2*)queue, (QueueNode_0201bdac*)eventTask);
            }
            ClearFlags00(gameResources, 0x40);
        } else {
            QueueReturnHomeTask_ov017_0219577c(0, 0, 0);
            Struct_ov017_021af66c* eventTask = static_cast<Struct_ov017_021af66c*>(gameResources->unknown_ptr_array_371c[6]);
            if (eventTask->isQueued_2_ != 0 && eventTask->unknown_cf_ == 2) {
                ClearNoticeQueue_02093a14(noticeQueue);
                RestartMapDisplay_020dc2d0(0);
            }
        }
        task->isFinished_1_ = 1;
    }
    int departedPlayerIndex = RemoveDepartedPlayer_ov017_02195658(gameResources);
    if (departedPlayerIndex > 0) {
        task->playerStates_1b_[departedPlayerIndex] = 0;
        if (battleManager->isQueued_2_ != 0) {
            void* battleScene = func_ov017_021b8468(battleManager);
            if (battleScene != 0) {
                func_ov000_02163b14(battleScene, (void*)departedPlayerIndex);
                OpenPlayerConnectingWindow_ov017_021afb8c(task, task->joiningPlayerName_e_);
            }
        }
    }
    if (battleManager->isQueued_2_ != 0) {
        void* battleScene = func_ov017_021b8468(battleManager);
        if (battleScene != 0) {
            func_ov000_02163b40(battleScene);
        }
    }
    if (task->isFinished_1_ == 0) {
        return;
    }
    if (task->isDisplaySaved_42_ != 0) {
        SetMainBrightness(gameResources, task->savedBrightness_3c_, 0);
        Set3DClearColorAndDepth_020c5588(task->savedClearColor_40_, 0, 0x7fff, 0, 0);
        ClearFlags04(gameResources, 0xffffffff);
        SetFlags04(gameResources, task->savedDisplayFlags_38_);
    }
    task->isJoining_b_ = 0;
    func_02046968((Struct_02046968*)queue);
    Struct_ov017_021af66c* eventTask = static_cast<Struct_ov017_021af66c*>(gameResources->unknown_ptr_array_371c[6]);
    int isControlRestored = 1;
    if (eventTask->isQueued_2_ != 0 && eventTask->unknown_cf_ == 2) {
        isControlRestored = 0;
    }
    if (isControlRestored) {
        GameObject* currentLeader = gameState->GetUnknownGameObject();
        if (currentLeader != 0) {
            EnablePlayerControl_020397c0(currentLeader);
            ApplyPlayerControlRequest_02039830(currentLeader);
        }
    }
    func_0205ce94(task->choiceList_48_);
    ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x800000);
    func_ov017_0218b5c0(1, -1);
    SetLoadingIndicator_020daf9c(0, 1, 0, 1);
    DISPCNT = (DISPCNT & ~0x1f00) | (task->savedPlaneMask_280_ << 8);
    ClearFlags04(gameResources, 0x40);
    if (task->pWorldState_288_ != 0) {
        func_02012da4(&gMainHeap_02114e20, task->pWorldState_288_);
        task->pWorldState_288_ = 0;
    }
    MessageWindow_02021b84* messageWindow = GetMessageWindow_020421a0();
#if defined(jpn)
    messageWindow->unknown_17ff_.unknown_0_2_ = 0;
#else
    messageWindow->isMessageHeld_19d0_ = 0;
#endif
    if (static_cast<Struct_ov017_021af66c*>(gameResources->unknown_ptr_3718)->isQueued_2_ == 0) {
        ClearGlobalFlags_020466f4(globalFlags, 0x40000);
    }
}
