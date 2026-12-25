#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_0201f500 {
    char unknown_0_[0x20];
    void* pImages_20_;
    int imageCount_24_;
    int imageCapacity_28_;
};

// USA: AllocateMinimapImages_020277c4
extern "C" ARM void AllocateMinimapImages_020277c4(struct Struct_0201f500* subScreenDisplay, int capacity, SafeAllocator* allocator) {
    subScreenDisplay->pImages_20_ = allocator->Allocate(capacity * 0x24);
    subScreenDisplay->imageCount_24_ = 0;
    subScreenDisplay->imageCapacity_28_ = capacity;
}
