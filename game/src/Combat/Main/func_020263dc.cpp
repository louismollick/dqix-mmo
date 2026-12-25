#include <globaldefs.h>

// USA: SetTreasureMapInfoAllocator_020263dc
extern "C" ARM void SetTreasureMapInfoAllocator_020263dc(unsigned char* display, void* allocator) {
#if defined(jpn)
    *(void**)(display + 0x6c0) = allocator;
#else
    *(void**)(display + 0x76c) = allocator;
#endif
}
