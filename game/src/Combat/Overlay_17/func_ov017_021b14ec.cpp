#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020a1e54 func_020a3bcc
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct VRAMBankSwitch_020979c0;
extern "C" void ResetVRAMBankSwitch_020979f4(struct VRAMBankSwitch_020979c0* bankSwitch);
extern "C" void func_020a1e54(int arg0);
extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void EnableCameraTurning_020a27ac(void* camera);

extern int gMainHeap_02114e20;
extern int data_ov017_021d83ec;

struct Struct_ov017_021b14ec {
    char unknown_0_[0x8];
    SafeAllocator allocator_8_;
    struct VRAMBankSwitch_020979c0* pBankSwitch_1c_;
};

// USA: FreeKrakPotTaskMemory_ov017_021b14ec
extern "C" ARM void FreeKrakPotTaskMemory_ov017_021b14ec(struct Struct_ov017_021b14ec* task) {
    if (task->pBankSwitch_1c_ != NULL) ResetVRAMBankSwitch_020979f4(task->pBankSwitch_1c_);
    data_ov017_021d83ec = 0;

    void* block = task->allocator_8_.GetSignedAllocator();
    if (block) {
        task->allocator_8_.Destroy();
        func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
    }

    func_020a1e54(1);
    PopSubOverlay_020a1f4c(1);
    int camera = GetFollowCamera_020100f8((char*)GameState::GetInstance());
    if (camera != 0) EnableCameraTurning_020a27ac((void*)camera);
}
