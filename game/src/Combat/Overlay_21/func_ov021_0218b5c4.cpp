#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_02012da4(AllocatorUnion*, void*);
extern AllocatorUnion gMainHeap_02114e20;

struct Struct_02000c9c_10 {
    char unknown_0_[0x2c];
    SafeAllocator allocator_2c_;
    char unknown_40_[0x40 - 0x2c - sizeof(SafeAllocator)];
    int pCreationMenu_40_;
};

// USA: DestroyHeroCreationScene_ov021_0218b5c4
extern "C" ARM void DestroyHeroCreationScene_ov021_0218b5c4(struct Struct_02000c9c_10* scene) {
    void* block = scene->allocator_2c_.GetSignedAllocator();
    scene->allocator_2c_.Destroy();
    func_02012da4(&gMainHeap_02114e20, block);
    scene->pCreationMenu_40_ = 0;
}
