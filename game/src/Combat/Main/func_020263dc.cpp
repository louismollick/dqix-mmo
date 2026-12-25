#include <globaldefs.h>

// USA: SetTreasureMapInfoAllocator_020263dc
extern "C" ARM void SetTreasureMapInfoAllocator_020263dc(unsigned char* display, void* allocator) {
    *(void**)(display + 0x76c) = allocator;
}
