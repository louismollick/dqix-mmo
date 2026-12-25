#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void LoadFileTables_020a0c0c(void);
struct Struct_0214e34c;
extern "C" struct Struct_0214e34c* GetTimedMessageQueue_020d7a50();
struct TimedMessageQueue_020d7aa0_2;
extern "C" void ClearTimedMessageQueue_020d7aa0(struct TimedMessageQueue_020d7aa0_2* queue);

extern int gMainHeap_02114e20;

struct Struct_ov017_021a55b0 {
    char unknown_0_[0x8];
    int step_8_;
    SafeAllocator allocator_c_;
};

// USA: FreeFieldMenuTaskMemory_ov017_021a55b0
extern "C" ARM void FreeFieldMenuTaskMemory_ov017_021a55b0(struct Struct_ov017_021a55b0* fieldMenuTask) {
    void* block = fieldMenuTask->allocator_c_.GetSignedAllocator();
    if (block != NULL) {
        fieldMenuTask->allocator_c_.Destroy();
        func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
        LoadFileTables_020a0c0c();
    }
    ClearTimedMessageQueue_020d7aa0((struct TimedMessageQueue_020d7aa0_2*)GetTimedMessageQueue_020d7a50());
    fieldMenuTask->allocator_c_.ResetAllocatorPointer();
    fieldMenuTask->step_8_ = 0;
}
