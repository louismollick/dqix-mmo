#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void func_02012da4(AllocatorUnion*, void*);
extern AllocatorUnion gMainHeap_02114e20;

struct Struct_ov017_021a79f0 {
    unsigned char unknown_0_[0x1c];
    int savedScreenLayers_1c_;
#if defined(jpn)
    unsigned char unknown_20_[0x1ec - 0x20];
#else
    unsigned char unknown1_20_[0x25c - 0x20];
#endif
    SafeAllocator allocator_25c_;
};

// USA: ReleaseStarflightPromptTask_ov017_021a79f0
extern "C" ARM void ReleaseStarflightPromptTask_ov017_021a79f0(struct Struct_ov017_021a79f0* task) {
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    ClearLoadedFontSet_02094b38(fontLoader, 0x205);
    CancelFontLoad_02094ab0(fontLoader);

    void* block = task->allocator_25c_.GetSignedAllocator();
    if (block != NULL) {
        task->allocator_25c_.Destroy();
        func_02012da4(&gMainHeap_02114e20, block);
    }

    LoadFileTables_020a0c0c();
    *(volatile unsigned int*)0x4000000 = (*(volatile unsigned int*)0x4000000 & ~0x1f00) | (task->savedScreenLayers_1c_ << 8);
}
