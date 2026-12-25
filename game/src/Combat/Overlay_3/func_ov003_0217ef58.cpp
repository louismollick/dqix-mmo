#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0217ef58_5140 = 0x12a4 };
#else
enum { Enum_ov003_0217ef58_5140 = 0x1414 };
#endif
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/GameResources.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

struct Struct_02018300_3;

struct Struct_ov003_0217ef58 {
    char unknown_0_[4];
    short state_4_;
    char unknown_6_[4];
    short entryMode_a_;
};

struct Struct_ov003_0217ef58_2 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    int entryMode_8_;
    Struct_ov003_0217ef58* pReception_c_;
    int state_10_;
    SafeAllocator allocator_14_;
    char unknown_28_[2];
    char bgControlSave_2a_[0x10];
};

extern "C" void SaveMainBGControl_02074af4(void* save);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void VectorizedMemset(void* arg0, int arg1, unsigned int arg2);
extern "C" void func_020a1df8(int arg0);
extern "C" void func_ov003_0216d63c(Struct_ov003_0217ef58* arg0);
extern "C" void AllocateInnReceptionBuffers_ov003_0216ae0c(Struct_ov003_0217ef58* receptionAddress, SafeAllocator* allocator);
extern "C" int func_ov003_0216af14(Struct_ov003_0217ef58* arg0);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void DisableCameraTurning_020a27b8(unsigned char* camera);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void func_ov003_0217f194(Struct_ov003_0217ef58_2* arg0);
extern "C" void FreeInnReceptionTask_ov003_0217f118(Struct_ov003_0217ef58_2* task);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void EnableCameraTurning_020a27ac(void* camera);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" void func_ov003_0217f1b8(unsigned char* arg0);
extern AllocatorUnion gMainHeap_02114e20;

// USA: UpdateInnReceptionTask_ov003_0217ef58
extern "C" ARM void UpdateInnReceptionTask_ov003_0217ef58(Struct_ov003_0217ef58_2* task) {
    GameState* gameState = GameState::GetInstance();

    if (task->state_10_ == 0) {
        SaveMainBGControl_02074af4(task->bgControlSave_2a_);
        SetFlags04(GetGameResources(), 0xc0);
        ReleaseFileTablesForSpace_020a0cc4(0x1e800);
        void* block = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0xb000);
        if (block == 0) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        VectorizedMemset(block, 0, 0xb000);
        task->allocator_14_.CreateTypeA(block, 0xb000);
        task->allocator_14_.Reset();
        task->pReception_c_ = (Struct_ov003_0217ef58*)task->allocator_14_.Allocate(Enum_ov003_0217ef58_5140);
        if (task->pReception_c_ == 0) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        func_020a1df8(3);
        func_ov003_0216d63c(task->pReception_c_);
        AllocateInnReceptionBuffers_ov003_0216ae0c(task->pReception_c_, &task->allocator_14_);
        task->pReception_c_->entryMode_a_ = task->entryMode_8_;
        DisablePlayerControl_020397cc((Struct_02018300_3*)gameState->GetUnknownGameObject(), 1);
        DisableCameraTurning_020a27b8((unsigned char*)GetFollowCamera_020100f8((char*)gameState));
        task->state_10_ = 1;
    } else if (task->state_10_ == 1) {
        if (func_ov003_0216af14(task->pReception_c_) == 0) {
            task->state_10_ = 2;
        }
        IsLocalWirelessHostDisconnected_ov017_021959b4();
        if (IsLocalWirelessHostDisconnected_ov017_021959b4() != 0 && task->pReception_c_->state_4_ != 5) {
            func_ov003_0217f194(task);
            task->state_10_ = 3;
        }
    } else if (task->state_10_ == 2) {
        FreeInnReceptionTask_ov003_0217f118(task);
        EnablePlayerControl_020397c0(gameState->GetUnknownGameObject());
        int camera = GetFollowCamera_020100f8((char*)gameState);
        EnableCameraTurning_020a27ac((void*)camera);
        ClearCameraFlags_020a28b0((unsigned char*)camera, 2);
        ClearFlags04(GetGameResources(), 0xc0);
        task->state_10_ = -1;
    } else if (task->state_10_ == 3) {
        if (func_ov003_0216af14(task->pReception_c_) == 0) {
            func_ov003_0217f1b8((unsigned char*)task);
        }
    }
}
