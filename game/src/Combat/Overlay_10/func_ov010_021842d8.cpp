#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern AllocatorUnion gMainHeap_02114e20;

extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void EnablePlayerControl_020397c0(void* object);

extern "C" void* GetEffectManager_02057924();
extern "C" void RemoveEffectResource_02057f00(void* effectManager, int effectId);
extern "C" void func_ov010_021842a0(void* arg0);

struct Struct_ov010_021842d8 {
    unsigned char unknown_0_[4];
    int loadTaskId_4_;
    unsigned char unknown_8_[0xc];
    SafeAllocator allocator_14_;
};

// USA: EndPitfallTask_ov010_021842d8
extern "C" ARM void EndPitfallTask_ov010_021842d8(struct Struct_ov010_021842d8* taskData) {
    RemoveEffectResource_02057f00(GetEffectManager_02057924(), 0x11);
    void* block = taskData->allocator_14_.GetSignedAllocator();
    if (block != NULL) {
        taskData->allocator_14_.Destroy();
        func_02012da4(&gMainHeap_02114e20, block);
    }
    if (taskData->loadTaskId_4_ >= 0) {
        int loader = (int)BackgroundLoader::GetInstance();
        ((BackgroundLoader*)(loader))->RemoveTask((int)(taskData->loadTaskId_4_));
        taskData->loadTaskId_4_ = -1;
    }
    GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
    if (currentLeader != NULL) {
        EnablePlayerControl_020397c0(currentLeader);
    }
    func_ov010_021842a0(taskData);
}
