#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern int gMainHeap_02114e20;

struct Struct_ov017_021bef84 {
    char unknown_0_[0x44];
    SafeAllocator allocator_44_;
};

// USA: FreeGrottoPopupTaskMemory_ov017_021bef84
extern "C" ARM void FreeGrottoPopupTaskMemory_ov017_021bef84(struct Struct_ov017_021bef84* task) {
    int gameResources = (int)GetGameResources();
    void* block = task->allocator_44_.GetSignedAllocator();
    if (block != NULL) {
        task->allocator_44_.Destroy();
        func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
    }
    ClearFlags04((GameResources*)gameResources, 0xc0);
}
