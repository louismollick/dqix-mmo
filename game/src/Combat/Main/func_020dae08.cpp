#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

#if defined(jpn)
#define func_020a1e54 func_020a3bcc
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void DestroyRoomSelectMenu_ov003_0217db88(void);
extern "C" int func_020a1e54(int arg0);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern int gMainHeap_02114e20;
extern "C" void LoadFileTables_020a0c0c(void);

struct Struct_020dae08 {
    char unknown_0_;
    char isFinished_1_;
    char unknown_2_[0xc - 2];
    int pRoomSelectMenu_c_;
    char unknown_10_[0x14 - 0xc - 4];
    SafeAllocator allocator_14_;
};

// USA: EndRoomSelectTask_020dae08
extern "C" ARM void EndRoomSelectTask_020dae08(struct Struct_020dae08* task) {
    if (task->pRoomSelectMenu_c_ != 0) {
        DestroyRoomSelectMenu_ov003_0217db88();
        task->pRoomSelectMenu_c_ = 0;
        func_020a1e54(1);
    }
    void* allocatorBlock = task->allocator_14_.GetSignedAllocator();
    if (allocatorBlock != NULL) {
        task->allocator_14_.Destroy();
        func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, allocatorBlock);
    }
    LoadFileTables_020a0c0c();
    task->isFinished_1_ = 1;
}
