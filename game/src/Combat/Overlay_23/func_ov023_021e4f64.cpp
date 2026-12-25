#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern unsigned int data_ov023_021fd6d4[10];

// USA: CreateCharacterModelAllocators_ov023_021e4f64
extern "C" ARM void CreateCharacterModelAllocators_ov023_021e4f64(void* characterModel, SafeAllocator* allocator) {
    for (int i = 0; i < 10; i++) {
        unsigned int size = data_ov023_021fd6d4[i];
        void* partMemory = allocator->Allocate(size);
        ((SafeAllocator*)((char*)characterModel + 0x6b8 + i * 0x14))->CreateTypeA(partMemory, size);
    }
    void* animationMemory = allocator->Allocate(0x1000);
    ((SafeAllocator*)((char*)characterModel + 0x780))->CreateTypeA(animationMemory, 0x1000);
}
