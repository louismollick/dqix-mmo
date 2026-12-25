#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/OverlayId.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct AllocatorUnion;
struct Struct_02018300_3;
struct TimedMessageQueue_020d7aa0_2;
struct LocalWireless_0202b2f0;
struct Struct_ov008_02189284;
struct Struct_ov008_0218936c;

extern "C" LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" TimedMessageQueue_020d7aa0_2* GetTimedMessageQueue_020d7a50();
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2* queue);
extern "C" void PushSubOverlay_020a1ef0(int subOverlayEntry);
extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void InitBattleRecordsDialog_ov008_02188f5c(void* battleRecordsDialog, int protagonistObjectIndex, int guest);
extern "C" void func_ov008_02189284(Struct_ov008_02189284* arg0, SafeAllocator* arg1);
extern "C" unsigned char func_ov008_0218936c(Struct_ov008_0218936c* arg0, unsigned int arg1);
extern "C" int IsLocalWirelessPlayerDisconnected_0202c578(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void ForceCloseBattleRecordsDialog_ov008_0218b240(void* battleRecordsDialog);
extern "C" void func_ov008_021894b8(void* arg0);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern char gMainHeap_02114e20;

struct Struct_ov017_021a9768 {
    char unknown_0_[0x14];
    int savedMainScreenLayers_14_;
};

struct Struct_ov017_021a9768_2 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[8 - 2];
    unsigned char step_8_;
    char unknown_9_[0xc - 9];
    SafeAllocator allocator_c_;
    Struct_ov017_021a9768* pBattleRecordsDialog_20_;
    signed char protagonistObjectIndex_24_;
    char unknown_25_[0x54 - 0x25];
    int pGuest_54_;
};

extern "C" void func_ov017_021a9714(Struct_ov017_021a9768_2* arg0);

// USA: UpdateBattleRecordsDialogTask_ov017_021a9768
extern "C" ARM void UpdateBattleRecordsDialogTask_ov017_021a9768(Struct_ov017_021a9768_2* task) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    LocalWireless_0202b2f0* wireless = func_0202ae18();
    DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
    SetFlags04((GameResources*)gameResources, 0xc0);
    if (task->step_8_ == 0) {
#if defined(jpn)
        ReleaseFileTablesForSpace_020a0cc4(0x1c704);
        void* block = AllocateRoundedSize_02012d88((AllocatorUnion*)&gMainHeap_02114e20, 0x1c704);
#else
        ReleaseFileTablesForSpace_020a0cc4(0x1c70c);
        void* block = AllocateRoundedSize_02012d88((AllocatorUnion*)&gMainHeap_02114e20, 0x1c70c);
#endif
        if (block == NULL) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        ClearTimedMessageQueue_020d7aa0(GetTimedMessageQueue_020d7a50());
#if defined(jpn)
        task->allocator_c_.CreateTypeA(block, 0x1c704);
#else
        task->allocator_c_.CreateTypeA(block, 0x1c70c);
#endif
        task->allocator_c_.Reset();
        PushSubOverlay_020a1ef0(1);
        LoadOverlay_020a1940(OVERLAY_ID(8));
#if defined(jpn)
        task->pBattleRecordsDialog_20_ = (Struct_ov017_021a9768*)task->allocator_c_.Allocate(0xec4);
#else
        task->pBattleRecordsDialog_20_ = (Struct_ov017_021a9768*)task->allocator_c_.Allocate(0xecc);
#endif
        if (task->pGuest_54_ == 0) {
            InitBattleRecordsDialog_ov008_02188f5c(task->pBattleRecordsDialog_20_, task->protagonistObjectIndex_24_, 0);
        } else {
            InitBattleRecordsDialog_ov008_02188f5c(task->pBattleRecordsDialog_20_, -1, task->pGuest_54_);
        }
        func_ov008_02189284((Struct_ov008_02189284*)task->pBattleRecordsDialog_20_, &task->allocator_c_);
        task->step_8_++;
        return;
    }
    if (task->step_8_ == 1) {
        if (func_ov008_0218936c((Struct_ov008_0218936c*)task->pBattleRecordsDialog_20_, gameState->GetTickCount())) {
            task->step_8_++;
        }
        if (IsLocalWirelessPlayerDisconnected_0202c578(wireless, 0)) {
            ForceCloseBattleRecordsDialog_ov008_0218b240(task->pBattleRecordsDialog_20_);
        }
        int isPlayerIndex = 0;
        if (task->protagonistObjectIndex_24_ >= 0 && task->protagonistObjectIndex_24_ <= 3) {
            isPlayerIndex = 1;
        }
        if (!isPlayerIndex) {
            return;
        }
        if (gameState->GetGameObjectByIndex(task->protagonistObjectIndex_24_) != NULL && !IsLocalWirelessPlayerDisconnected_0202c578(wireless, task->protagonistObjectIndex_24_)) {
            return;
        }
        ForceCloseBattleRecordsDialog_ov008_0218b240(task->pBattleRecordsDialog_20_);
        return;
    }
    if (task->step_8_ == 2) {
        func_ov008_021894b8(task->pBattleRecordsDialog_20_);
        task->step_8_++;
        return;
    }
    if (task->step_8_ != 3) {
        return;
    }
    EnablePlayerControl_020397c0(GameState::GetInstance()->GetUnknownGameObject());
    *(volatile unsigned int*)0x4000000 = (task->pBattleRecordsDialog_20_->savedMainScreenLayers_14_ << 8) | (*(volatile unsigned int*)0x4000000 & ~0x1f00);
    task->pBattleRecordsDialog_20_ = NULL;
    PopSubOverlay_020a1f4c(1);
    func_ov017_021a9714(task);
    LoadFileTables_020a0c0c();
    ClearFlags04((GameResources*)gameResources, 0x80);
    task->isFinished_1_ = 1;
}
