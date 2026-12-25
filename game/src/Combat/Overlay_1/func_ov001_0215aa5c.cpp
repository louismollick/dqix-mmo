#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern SafeAllocator* data_ov001_021658b8[8];

// USA: DestroyScriptAllocators_ov001_0215aa5c
extern "C" ARM void DestroyScriptAllocators_ov001_0215aa5c(void) {
    for (int i = 0; i < 8; i++) {
        SafeAllocator* allocator = data_ov001_021658b8[i];
        if (allocator == NULL) continue;
        if (allocator->GetSignedAllocator() == NULL) continue;
        data_ov001_021658b8[i]->Destroy();
        data_ov001_021658b8[i] = NULL;
    }
}
