#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern int gMainHeap_02114e20;

// USA: FreeBattleRecordsTaskMemory_ov017_021c07d0
extern "C" ARM void FreeBattleRecordsTaskMemory_ov017_021c07d0(char* recordsMenu) {
    int* battleRecordsPointer = (int*)(recordsMenu + 0x1c);
    if (*battleRecordsPointer != 0) {
        PopSubOverlay_020a1f4c(1);
        *battleRecordsPointer = 0;
    }
    SafeAllocator* allocator = (SafeAllocator*)(recordsMenu + 0x8);
    void* block = allocator->GetSignedAllocator();
    if (block == NULL) return;
    allocator->Destroy();
    func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
}
