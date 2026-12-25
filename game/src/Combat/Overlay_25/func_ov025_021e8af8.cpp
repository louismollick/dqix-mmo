#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Graphics/TextureArena.h"

struct SafeAllocator;
struct TextureVRAMArea_0203d028;

struct Struct_ov025_021e8af8 {
    char unknown_0_[0x10];
    SafeAllocator* pAllocators_10_[4];
    TextureVRAMArea_0203d028* pTextureArenas_20_[4];
    unsigned char resourceLevel_30_;
};

extern "C" void _ZN13SafeAllocator7DestroyEv(SafeAllocator*, unsigned int);
extern "C" void ReleaseBACTResourcesFromLevel_ov025_021e8bc4(Struct_ov025_021e8af8*, unsigned int);

// USA: func_ov025_021e8af8
extern "C" ARM void func_ov025_021e8af8(Struct_ov025_021e8af8* arg0) {
    if (arg0->resourceLevel_30_ == 0) {
        return;
    }
    ReleaseBACTResourcesFromLevel_ov025_021e8bc4(arg0, arg0->resourceLevel_30_);
    void* var0 = arg0->pAllocators_10_[arg0->resourceLevel_30_]->GetSignedAllocator();
    _ZN13SafeAllocator7DestroyEv(arg0->pAllocators_10_[arg0->resourceLevel_30_], arg0->resourceLevel_30_);
    arg0->pAllocators_10_[arg0->resourceLevel_30_ - 1]->Free(var0);
    ((TextureArena*)(arg0->pTextureArenas_20_[arg0->resourceLevel_30_]))->Reset();
    arg0->resourceLevel_30_--;
}
