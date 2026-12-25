#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern void* data_ov001_021658b8[8];

// USA: ResetScriptAllocators_ov001_0215aa14
extern "C" ARM void ResetScriptAllocators_ov001_0215aa14(SafeAllocator* allocator) {
    int i;
    for (i = 0; i < 8; i++) {
        data_ov001_021658b8[i] = NULL;
    }
    if (allocator != NULL) {
        allocator->GetMaxPossibleAllocation();
        data_ov001_021658b8[0] = allocator;
    }
}
