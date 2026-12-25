#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern char data_ov016_0219d0c0[];

static const int allocatorOffset = 8;

// USA: FreeMovieMemory_ov016_0218bca8
extern "C" ARM void FreeMovieMemory_ov016_0218bca8(void* block) {
    SafeAllocator* allocator = *(SafeAllocator**)(data_ov016_0219d0c0 + allocatorOffset);
    allocator->Free(block);
}
