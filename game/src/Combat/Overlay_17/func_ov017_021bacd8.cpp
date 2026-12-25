#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

#if defined(jpn)
enum { Enum_ov017_021bacd8_62524 = 0xf454, Enum_ov017_021bacd8_1020 = 0x414 };
#else
enum { Enum_ov017_021bacd8_62524 = 0xf43c, Enum_ov017_021bacd8_1020 = 0x3fc };
#endif

extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void func_020a1df8(int arg0);

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);

struct Struct_ov017_021bac8c;
extern "C" void func_ov017_021bac8c(struct Struct_ov017_021bac8c* arg0);

extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);

extern "C" void ResetInn_ov003_0215c650(void* inn);
extern "C" void CreateInnAllocators_ov003_0215c568(void* inn, void* allocator);
extern "C" void func_ov003_0215caa4(void* arg0);
extern "C" int UpdateInn_ov003_0215c924(void* inn, int ticks);
extern "C" void CloseInn_ov003_0215c800(void* inn);

extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern AllocatorUnion gMainHeap_02114e20;

struct Struct_ov017_021bacd8 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    int step_8_;
    SafeAllocator allocator_c_;
    void* pInn_20_;
};

// USA: UpdateInnTask_ov017_021bacd8
extern "C" ARM void UpdateInnTask_ov017_021bacd8(Struct_ov017_021bacd8* innTask) {
    GameState* gameState = GameState::GetInstance();
    unsigned int* gameResources = ((unsigned int*)GetGameResources());
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    int camera = GetFollowCamera_020100f8((char*)gameState);
    SetFlags04((GameResources*)gameResources, 0xc0);
    DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
    SetCameraFlags_020a28a0((unsigned char*)camera, 3);
    int tickCount = (int)gameState->GetTickCount();
    if (tickCount < 0) {
        tickCount = 1;
    }
    int step = innTask->step_8_;
    if (step == 0) {
        ReleaseFileTablesForSpace_020a0cc4(Enum_ov017_021bacd8_62524);
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, Enum_ov017_021bacd8_62524);
        if (bufferStart == NULL) {
            LoadFileTables_020a0c0c();
            innTask->isFinished_1_ = 1;
            return;
        }
        innTask->allocator_c_.CreateTypeA(bufferStart, Enum_ov017_021bacd8_62524);
        innTask->allocator_c_.Reset();
        void* inn = innTask->allocator_c_.Allocate(Enum_ov017_021bacd8_1020);
        innTask->pInn_20_ = inn;
        if (inn == NULL) {
            LoadFileTables_020a0c0c();
            innTask->isFinished_1_ = 1;
            return;
        }
        func_020a1df8(3);
        ResetInn_ov003_0215c650(innTask->pInn_20_);
        CreateInnAllocators_ov003_0215c568(innTask->pInn_20_, &innTask->allocator_c_);
        innTask->step_8_ += 1;
        return;
    }
    if (step == 1) {
        if (IsLocalWirelessHostDisconnected_ov017_021959b4() != 0) {
            func_ov003_0215caa4(innTask->pInn_20_);
        }
        if (UpdateInn_ov003_0215c924(innTask->pInn_20_, tickCount) != 0) {
            innTask->step_8_ += 1;
        }
        return;
    }
    if (step == 2) {
        CloseInn_ov003_0215c800(innTask->pInn_20_);
        innTask->step_8_ += 1;
        return;
    }
    if (step != 3) {
        return;
    }
    func_ov017_021bac8c((struct Struct_ov017_021bac8c*)innTask);
    ClearFlags04((GameResources*)gameResources, 0xc0);
    EnablePlayerControl_020397c0(currentLeader);
    ClearCameraFlags_020a28b0((unsigned char*)camera, 3);
    LoadFileTables_020a0c0c();
    innTask->isFinished_1_ = 1;
}
