#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Graphics/TextureArena.h"

struct SafeAllocator;
struct TextureVRAMArea_0203d028;

struct Struct_ov025_021e8b6c {
    char unknown_0_[0x10];
    SafeAllocator* pAllocators_10_[4];
    TextureVRAMArea_0203d028* pTextureArenas_20_[4];
    unsigned char resourceLevel_30_;
};

extern "C" void ReleaseBACTResourcesFromLevel_ov025_021e8bc4(Struct_ov025_021e8b6c*, unsigned int);

// USA: func_ov025_021e8b6c
extern "C" ARM void func_ov025_021e8b6c(Struct_ov025_021e8b6c* arg0) {
    arg0->pAllocators_10_[arg0->resourceLevel_30_]->Reset();
    ((TextureArena*)(arg0->pTextureArenas_20_[arg0->resourceLevel_30_]))->Reset();
    ReleaseBACTResourcesFromLevel_ov025_021e8bc4(arg0, arg0->resourceLevel_30_);
}
