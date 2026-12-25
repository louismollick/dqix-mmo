#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "Combat/MapDisplay.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

class AllocatorUnion;
extern "C" int func_02012da4(AllocatorUnion*, void*);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);

extern AllocatorUnion gMainHeap_02114e20;
extern int data_ov017_021d669c[];

// USA: FreeFieldAllocatorsForBattle_ov017_021a050c
extern "C" ARM void FreeFieldAllocatorsForBattle_ov017_021a050c(GameResources* gameResources) {
    Struct_02020554* subScreenDisplay = gameResources->unknown_ptr_36d0;
    ResetSubScreenDisplay_02020720(subScreenDisplay);

    for (int i = 0; data_ov017_021d669c[i] >= 0; i++) {
        int allocatorIndex = data_ov017_021d669c[i];
        void* block = gameResources->allocator_array_38[allocatorIndex].GetSignedAllocator();
        gameResources->allocator_array_38[allocatorIndex].Destroy();
        gameResources->allocator_array_38[allocatorIndex].ResetAllocatorPointer();
        if (block != NULL) {
            func_02012da4(&gMainHeap_02114e20, block);
        }
    }

    void* buffer = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x6f78);
    gameResources->allocator_array_38[5].CreateTypeA(buffer, 0x6f78);
}
