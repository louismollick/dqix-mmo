#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

// USA: InitializeAllocationList_020bdbe0
extern "C" ARM void InitializeAllocationList_020bdbe0(SignedAllocatorList* allocationList) {
    allocationList->Initialize(0);
}
