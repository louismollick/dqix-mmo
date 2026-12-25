#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "NitroSDK/Graphics.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

struct Struct_02018300_3;

struct Struct_ov003_0217e3b8
{
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    int state_8_;
    SafeAllocator allocator_c_;
    void* pBank_20_;
};

extern "C" unsigned int* GetResources_0200fb8c(int* gameState);
extern "C" char* GetFollowCamera_020100f8(char* gameState);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_020a1df8(int arg0);
extern "C" void func_ov003_021681c8(void* arg0);
extern "C" void func_ov003_021680d4(void* arg0, SafeAllocator* arg1);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void func_ov003_021685cc(void* arg0);
extern "C" int func_ov003_02168438(void* arg0, int arg1);
extern "C" void CloseBank_ov003_02168324(void* bank);
extern "C" int func_ov003_021685c4(void* arg0);
extern "C" void func_ov003_0217e36c(Struct_ov003_0217e3b8* arg0);

extern AllocatorUnion gMainHeap_02114e20;

// USA: UpdateBankTask_ov003_0217e3b8
extern "C" ARM void UpdateBankTask_ov003_0217e3b8(Struct_ov003_0217e3b8* task)
{
    GameState* gameState = GameState::GetInstance();
    unsigned int* gameResources = GetResources_0200fb8c((int*)gameState);
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    char* camera = GetFollowCamera_020100f8((char*)gameState);
    SetFlags04((GameResources*)gameResources, 0xc0);
    DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
    SetCameraFlags_020a28a0((unsigned char*)camera, 3);
    int ticks = gameState->GetTickCount();
    if (ticks < 0)
        ticks = 1;

    if (task->state_8_ == 0)
    {
        ReleaseFileTablesForSpace_020a0cc4(R(0x16e14,0x16e18));
        void* block = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, R(0x16e14,0x16e18));
        if (block == 0)
        {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        task->allocator_c_.CreateTypeA(block, R(0x16e14,0x16e18));
        task->allocator_c_.Reset();
        task->pBank_20_ = task->allocator_c_.Allocate(R(0x5d4,0x5d8));
        if (task->pBank_20_ == 0)
        {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        func_020a1df8(3);
        func_ov003_021681c8(task->pBank_20_);
        func_ov003_021680d4(task->pBank_20_, &task->allocator_c_);
        task->state_8_++;
    }
    else if (task->state_8_ == 1)
    {
        if (IsLocalWirelessHostDisconnected_ov017_021959b4())
            func_ov003_021685cc(task->pBank_20_);
        if (func_ov003_02168438(task->pBank_20_, ticks))
            task->state_8_++;
    }
    else if (task->state_8_ == 2)
    {
        CloseBank_ov003_02168324(task->pBank_20_);
        task->state_8_++;
    }
    else if (task->state_8_ == 3)
    {
        DISPCNT = (DISPCNT & ~0x1f00) | (func_ov003_021685c4(task->pBank_20_) << 8);
        func_ov003_0217e36c(task);
        ClearFlags04((GameResources*)gameResources, 0xc0);
        EnablePlayerControl_020397c0(currentLeader);
        ClearCameraFlags_020a28b0((unsigned char*)camera, 3);
        LoadFileTables_020a0c0c();
        task->isFinished_1_ = 1;
    }
}
