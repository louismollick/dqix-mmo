#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" unsigned char* GetFollowCamera_020100f8(char* gameState);
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
struct CallToArms_02092aa4;
extern "C" void ResetCallToArms_02092aa4(CallToArms_02092aa4*, int);
extern "C" void func_02092a74(SafeAllocator* arg0, SafeAllocator* arg1);
extern "C" int ReleaseFileTablesForSpace_020a0cc4(int neededSize);
extern "C" void LoadFileTables_020a0c0c();
extern "C" int UpdateCallToArms_02092bcc(struct CallToArms_02092aa4* callToArms, int ticks);
extern "C" void ReleaseCallToArms_02092b34(struct CallToArms_02092aa4* callToArms);

extern AllocatorUnion gMainHeap_02114e20;
extern struct CallToArms_02092aa4* gCallToArms_ov017_021d8474;

struct Struct_ov017_021c01a4 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    unsigned char unknown_2_[6];
    SafeAllocator allocator_8_;
    int step_1c_;
    signed char callerIndex_20_;
};

extern "C" void func_ov017_021c0160(struct Struct_ov017_021c01a4* arg0);

// USA: UpdateCallToArmsTask_ov017_021c01a4
extern "C" ARM void UpdateCallToArmsTask_ov017_021c01a4(struct Struct_ov017_021c01a4* task) {
    GameState* gameState = GameState::GetInstance();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
    unsigned char* camera = GetFollowCamera_020100f8((char*)gameState);
    SetCameraFlags_020a28a0(camera, 1);

    if (task->step_1c_ == 0) {
        ReleaseFileTablesForSpace_020a0cc4(0xc3c);
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0xc3c);
        if (bufferStart == NULL) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        task->allocator_8_.CreateTypeA(bufferStart, 0xc3c);
        task->allocator_8_.Reset();
        gCallToArms_ov017_021d8474 = (struct CallToArms_02092aa4*)task->allocator_8_.Allocate(0x3c);
        if (gCallToArms_ov017_021d8474 == NULL) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        ResetCallToArms_02092aa4(gCallToArms_ov017_021d8474, task->callerIndex_20_);
        func_02092a74((SafeAllocator*)gCallToArms_ov017_021d8474, &task->allocator_8_);
        task->step_1c_++;
    } else if (task->step_1c_ == 1) {
        if (UpdateCallToArms_02092bcc(gCallToArms_ov017_021d8474, GameState::GetInstance()->GetTickCount())) {
            task->step_1c_++;
        }
    } else if (task->step_1c_ == 2) {
        ReleaseCallToArms_02092b34(gCallToArms_ov017_021d8474);
        task->step_1c_++;
    } else if (task->step_1c_ == 3) {
        func_ov017_021c0160(task);
        ClearCameraFlags_020a28b0(camera, 1);
        EnablePlayerControl_020397c0(currentLeader);
        task->step_1c_++;
        task->isFinished_1_ = 1;
        LoadFileTables_020a0c0c();
    }
}
