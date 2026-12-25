#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/OverlayId.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

#if defined(jpn)
enum { Enum_ov017_021c17fc_189632 = 0x2d0fc, Enum_ov017_021c17fc_28 = 0x14, Enum_ov017_021c17fc_5308 = 0x14f8, Enum_ov017_021c17fc_5312 = 0x14fc };
#else
enum { Enum_ov017_021c17fc_189632 = 0x2e4c0, Enum_ov017_021c17fc_28 = 0x1c, Enum_ov017_021c17fc_5308 = 0x14bc, Enum_ov017_021c17fc_5312 = 0x14c0 };
#endif

struct AllocatorUnion;
struct Struct_02018300_3;

extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void func_020a1df8(int arg0);
extern "C" void PushSubOverlay_020a1ef0(int subOverlayEntry);
extern "C" void func_ov012_021843d4(void* arg0);
extern "C" void func_ov012_02184884(void* arg0, SafeAllocator* arg1);
extern "C" int UpdateProfileMenu_ov012_02184acc(void* profileMenu, unsigned int ticks);
extern "C" void CloseProfileMenu_ov012_02185af0(void* profileMenu);
extern "C" void RestartMapDisplay_020dc2d0(int modeOverride);
extern "C" void func_ov017_021a5530(char* arg0);
extern "C" void QueueInnReceptionTask_ov017_0218d77c(GameResources* gameResources, int entryMode);
extern char gMainHeap_02114e20;

struct Struct_ov017_021c17fc {
    char unknown_0_[Enum_ov017_021c17fc_28];
    int savedMainScreenLayers_1c_;
    char unknown_20_[Enum_ov017_021c17fc_5308 - Enum_ov017_021c17fc_28 - 4];
    unsigned char isReturningToField_14bc_;
};

struct Struct_ov017_021c17fc_2 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[8 - 2];
    SafeAllocator allocator_8_;
    unsigned char step_1c_;
    unsigned char isOpenedFromField_1d_;
    char unknown_1e_[0x20 - 0x1e];
    Struct_ov017_021c17fc* pProfileMenu_20_;
};

extern "C" void FreeProfileSettingsTaskMemory_ov017_021c1a24(Struct_ov017_021c17fc_2* task);

// USA: UpdateProfileSettingsTask_ov017_021c17fc
extern "C" ARM void UpdateProfileSettingsTask_ov017_021c17fc(Struct_ov017_021c17fc_2* task) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
    SetFlags04(gameResources, 0xc0);
    unsigned char* camera = (unsigned char*)GetFollowCamera_020100f8((char*)gameState);
    SetCameraFlags_020a28a0(camera, 3);
    if (task->step_1c_ == 0) {
        ReleaseFileTablesForSpace_020a0cc4(Enum_ov017_021c17fc_189632);
        void* bufferStart = AllocateRoundedSize_02012d88((AllocatorUnion*)&gMainHeap_02114e20, Enum_ov017_021c17fc_189632);
        if (bufferStart == NULL) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        task->allocator_8_.CreateTypeA(bufferStart, Enum_ov017_021c17fc_189632);
        task->allocator_8_.Reset();
#if !defined(jpn)
        if (task->isOpenedFromField_1d_) {
            func_020a1df8(3);
        }
#endif
        LoadOverlay_020a1940(OVERLAY_ID(12));
        PushSubOverlay_020a1ef0(1);
        task->pProfileMenu_20_ = (Struct_ov017_021c17fc*)task->allocator_8_.Allocate(Enum_ov017_021c17fc_5312);
        func_ov012_021843d4(task->pProfileMenu_20_);
        func_ov012_02184884(task->pProfileMenu_20_, &task->allocator_8_);
        task->step_1c_++;
        return;
    }
    if (task->step_1c_ == 1) {
        if (UpdateProfileMenu_ov012_02184acc(task->pProfileMenu_20_, gameState->GetTickCount())) {
            task->step_1c_++;
        }
        return;
    }
    if (task->step_1c_ == 2) {
        CloseProfileMenu_ov012_02185af0(task->pProfileMenu_20_);
        task->step_1c_++;
        return;
    }
    if (task->step_1c_ != 3) {
        return;
    }
    unsigned char isReturningToField = task->pProfileMenu_20_->isReturningToField_14bc_;
    *(volatile unsigned int*)0x4000000 = (task->pProfileMenu_20_->savedMainScreenLayers_1c_ << 8) | (*(volatile unsigned int*)0x4000000 & ~0x1f00);
    FreeProfileSettingsTaskMemory_ov017_021c1a24(task);
    RestartMapDisplay_020dc2d0(0);
    if (task->isOpenedFromField_1d_) {
        if (isReturningToField) {
            EnablePlayerControl_020397c0(currentLeader);
            ClearCameraFlags_020a28b0(camera, 3);
            ClearFlags04(gameResources, 0xc0);
        } else {
            func_ov017_021a5530((char*)gameResources);
        }
    } else {
        QueueInnReceptionTask_ov017_0218d77c(gameResources, 1);
    }
    LoadFileTables_020a0c0c();
    task->isFinished_1_ = 1;
}
