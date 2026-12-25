#if defined(jpn)
enum { Enum_020dac94_228 = 0xe0 };
#else
enum { Enum_020dac94_228 = 0xe4 };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" int func_ov003_0217ce3c(void*);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" int func_ov003_0217daf0(void*);
extern "C" void func_ov003_0217cd24(void*, void*);
extern "C" void EndRoomSelectTask_020dae08(void*);

struct AllocatorTypeB_02114e20;
extern "C" unsigned int GetMaxPossibleAllocation_02012dd0(struct AllocatorTypeB_02114e20* allocator);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern AllocatorUnion gMainHeap_02114e20;

extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void DisableCameraTurning_020a27b8(unsigned char* camera);
extern "C" void EnableCameraTurning_020a27ac(void* camera);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void func_020a1df8(int arg0);
extern "C" void func_020daeb0(void* arg0);

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);

struct Struct_020dac94 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[0xa];
    void* pRoomSelectMenu_c_;
    int step_10_;
    SafeAllocator allocator_14_;
};

// USA: UpdateRoomSelectTask_020dac94
extern "C" ARM void UpdateRoomSelectTask_020dac94(void* task, void*) {
    struct Struct_020dac94* roomSelectTask = (struct Struct_020dac94*)task;
    GameState* gameState = GameState::GetInstance();
    int step = roomSelectTask->step_10_;
    if (step == 0) {
        SetFlags04(GetGameResources(), 0xc0);
        unsigned int maxAllocation = GetMaxPossibleAllocation_02012dd0((struct AllocatorTypeB_02114e20*)&gMainHeap_02114e20);
        if (maxAllocation < 0x6000) {
            ReleaseFileTablesForSpace_020a0cc4(0x6000);
        }
        void* allocatorBlock = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x6000);
        if (allocatorBlock == NULL) {
            LoadFileTables_020a0c0c();
            roomSelectTask->isFinished_1_ = 1;
            return;
        }
        roomSelectTask->allocator_14_.CreateTypeA(allocatorBlock, 0x6000);
        roomSelectTask->allocator_14_.Reset();
        void* roomSelectMenu = roomSelectTask->allocator_14_.Allocate(Enum_020dac94_228);
        roomSelectTask->pRoomSelectMenu_c_ = roomSelectMenu;
        if (roomSelectMenu == NULL) {
            LoadFileTables_020a0c0c();
            roomSelectTask->isFinished_1_ = 1;
            return;
        }
        func_020a1df8(3);
        func_ov003_0217daf0(roomSelectTask->pRoomSelectMenu_c_);
        func_ov003_0217cd24(roomSelectTask->pRoomSelectMenu_c_, &roomSelectTask->allocator_14_);
        GameObject* currentLeader = gameState->GetUnknownGameObject();
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
        int camera = GetFollowCamera_020100f8((char*)gameState);
        DisableCameraTurning_020a27b8((unsigned char*)camera);
        roomSelectTask->step_10_ = 1;
        return;
    }
    if (step == 1) {
        void* roomSelectMenu = roomSelectTask->pRoomSelectMenu_c_;
        if (func_ov003_0217ce3c(roomSelectMenu) == 0) {
            roomSelectTask->step_10_ = 2;
        }
        if (IsLocalWirelessHostDisconnected_ov017_021959b4() != 0) {
            func_020daeb0(task);
            roomSelectTask->step_10_ = 3;
        }
        return;
    }
    if (step != 2) {
        return;
    }
    EndRoomSelectTask_020dae08(task);
    GameObject* leader = gameState->GetUnknownGameObject();
    EnablePlayerControl_020397c0(leader);
    int followCamera = GetFollowCamera_020100f8((char*)gameState);
    EnableCameraTurning_020a27ac((void*)followCamera);
    ClearCameraFlags_020a28b0((unsigned char*)followCamera, 2);
    ClearFlags04(GetGameResources(), 0xc0);
    roomSelectTask->step_10_ = -1;
}
