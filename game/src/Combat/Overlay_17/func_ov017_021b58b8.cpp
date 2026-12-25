#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov017_021b58b8_1804 = 0x4fc };
#else
enum { Enum_ov017_021b58b8_1804 = 0x70c };
#endif

#include "Resource/GameResources.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void DisableCameraFollow_020a27a0(void* camera);
extern "C" void EnableCameraFollow_020a2794(void* camera);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void func_ov017_0218d5ac(void* arg0);
struct Queue_02046b38;
struct QueueNode_02046b38_2;
extern "C" int IsNodeInQueue_02046b38(Queue_02046b38* queue, QueueNode_02046b38_2* node);
extern "C" void EndPotOrBarrelLoot_ov017_021b5a30(void* task);

typedef int (*Type_ov017_021b58b8)(void*);
struct Struct_ov017_021d6c04 { Type_ov017_021b58b8 stepHandlers_0_[7]; };
extern Struct_ov017_021d6c04 gPotOrBarrelLootStepHandlers_ov017_021d6c04;

struct Struct_ov017_021b58b8 {
    unsigned char unknown_0_[0x1];
    unsigned char isFinished_1_;
    unsigned char unknown_2_[0x6];
    int step_8_;
    unsigned char unknown_c_[0xc];
    unsigned short waitTime_18_;
    unsigned char unknown_1a_[0x3a];
    unsigned char isMiniMedal_54_;
};

// USA: UpdatePotOrBarrelLootTask_ov017_021b58b8
extern "C" ARM void UpdatePotOrBarrelLootTask_ov017_021b58b8(Struct_ov017_021b58b8* task, QueueNode_02046b38_2* queue) {
    if (task->waitTime_18_ != 0) {
        GameState* gameState = GameState::GetInstance();
        GameObject* currentLeader = gameState->GetUnknownGameObject();
        if (currentLeader != 0) {
            unsigned int deltaTime = (unsigned int)gameState->GetEffectiveDeltaTime();
            if (deltaTime < task->waitTime_18_) {
                DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
                *(unsigned short*)((char*)currentLeader + 0xb2) = 0;
                task->waitTime_18_ = task->waitTime_18_ - deltaTime;
                int followCamera = GetFollowCamera_020100f8((char*)gameState);
                if (followCamera != 0) {
                    DisableCameraFollow_020a27a0((void*)followCamera);
                }
                GameResources* resources = GetGameResources();
                if (resources != 0) {
                    SetFlags04(resources, 0x80);
                }
            } else if (task->isMiniMedal_54_ == 0) {
                EnablePlayerControl_020397c0((void*)currentLeader);
                task->waitTime_18_ = 0;
                int followCamera = GetFollowCamera_020100f8((char*)gameState);
                if (followCamera != 0) {
                    EnableCameraFollow_020a2794((void*)followCamera);
                }
                GameResources* resources = GetGameResources();
                if (resources != 0) {
                    ClearFlags04(resources, 0x80);
                }
            }
        }
    }

    GameResources* gameResources = GetGameResources();
    if (gameResources != 0) {
        func_ov017_0218d5ac((void*)gameResources);
    }

    Struct_ov017_021d6c04 stepHandlers = gPotOrBarrelLootStepHandlers_ov017_021d6c04;
    Type_ov017_021b58b8 stepHandler = stepHandlers.stepHandlers_0_[task->step_8_];
    if (stepHandler != 0) {
        task->step_8_ = stepHandler(task);
    }

    if (IsNodeInQueue_02046b38((Queue_02046b38*)queue, *(QueueNode_02046b38_2**)((char*)gameResources + 0x3000 + Enum_ov017_021b58b8_1804)) != 0) {
        task->isFinished_1_ = 1;
        EndPotOrBarrelLoot_ov017_021b5a30(task);
    }
    if (task->isFinished_1_ != 0) {
        ClearFlags04(gameResources, 0x40);
    }
}
