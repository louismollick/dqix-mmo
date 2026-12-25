#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

// USA: InitLoadingIndicatorAllocator_020dbc48
extern "C" ARM SafeAllocator* InitLoadingIndicatorAllocator_020dbc48(SafeAllocator* allocator) {
    allocator->ResetAllocatorPointer();
    return allocator;
}
