#include <globaldefs.h>

#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
struct Struct_ov017_021a7c94;
extern "C" void func_ov017_021a7d78(struct Struct_ov017_021a7c94* arg0);

extern int gMainHeap_02114e20;

struct Struct_ov017_021a7dd8 {
    char unknown_0_[0x8];
    SafeAllocator allocator_8_;
};

// USA: DestroyItemTransferReceiveTask_ov017_021a7dd8
extern "C" ARM void DestroyItemTransferReceiveTask_ov017_021a7dd8(struct Struct_ov017_021a7dd8* task) {
    void* block = task->allocator_8_.GetSignedAllocator();
    if (block != NULL) {
        task->allocator_8_.Destroy();
        func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
    }
    func_ov017_021a7d78((struct Struct_ov017_021a7c94*)task);
}
