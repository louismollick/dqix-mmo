#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_ov017_0218d5c8(unsigned char* arg0);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void EnableCameraFollow_020a2794(void* camera);

extern int gMainHeap_02114e20;

struct Struct_ov017_021ae760 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    unsigned char unknown_2_[9];
    unsigned char isMiniMedal_b_;
    unsigned char unknown_c_[0x20];
    SafeAllocator effectAllocator_2c_;
};

// USA: EndChestOpeningTask_ov017_021ae760
extern "C" ARM void EndChestOpeningTask_ov017_021ae760(struct Struct_ov017_021ae760* task) {
    void* gameResources = GetGameResources();
    task->isFinished_1_ = 1;
    unsigned char isMiniMedal = task->isMiniMedal_b_;
    if (isMiniMedal != 0 && gameResources != NULL) {
        func_ov017_0218d5c8((unsigned char*)gameResources);
        void* allocatorHeader = task->effectAllocator_2c_.GetSignedAllocator();
        if (allocatorHeader != NULL) {
            task->effectAllocator_2c_.Destroy();
            func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, allocatorHeader);
        }
        task->isMiniMedal_b_ = 0;
    }

    GameState* gameState = GameState::GetInstance();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (currentLeader != NULL) {
        EnablePlayerControl_020397c0(currentLeader);
    }
    int camera = GetFollowCamera_020100f8((char*)gameState);
    if (camera != 0) {
        EnableCameraFollow_020a2794((void*)camera);
    }

    if (gameResources == NULL) return;
    ClearFlags04((GameResources*)gameResources, 0x80);
}
