#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"

extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void InitPartyMemberSlotAllocators_020542b4(void* slot, void* sourceAllocator, void* textureArena);

extern AllocatorUnion gMainHeap_02114e20;

struct Struct_ov017_021d6984 {
    int unknown_0_;
    unsigned int unknown_4_;
};
extern Struct_ov017_021d6984 gGameResourcesAllocatorSizes_ov017_021d6984[];

struct Struct_ov017_021d6924 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};
extern Struct_ov017_021d6924 gGameResourcesTextureArenaSizes_ov017_021d6924[];

struct Struct_02000c9c_57 {
    char unknown_0_[0x70];
};

struct Struct_ov017_021a02f0 {
    short unknown_0_;
    short unknown_2_;
    char unknown_4_[0x5ec - 0x4];
};

struct Struct_ov017_021a02f0_2 {
    int unknown_0_[10];
    int unknown_28_[2];
};

struct Struct_ov017_021a02f0_3 {
    char unknown_0_[0x38];
#if defined(jpn)
    SafeAllocator unknown_38_[29];
#else
    SafeAllocator unknown_38_[33];
#endif
#if defined(jpn)
    Struct_02000c9c_57 unknown_2cc_[32];
#else
    Struct_02000c9c_57 unknown_2cc_[36];
#endif
    char unknown_128c_[0x12c8 - 0x128c];
    Struct_ov017_021a02f0 unknown_12c8_[4];
    Struct_ov017_021a02f0_2 unknown_2a78_[3];
};

// USA: func_ov017_021a02f0
extern "C" ARM void func_ov017_021a02f0(Struct_ov017_021a02f0_3* arg0) {
    int var0;
    unsigned int var1;

    for (var0 = 0; (var1 = gGameResourcesAllocatorSizes_ov017_021d6984[var0].unknown_4_) != 0; var0++) {
        void* var2 = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, var1);
        arg0->unknown_38_[gGameResourcesAllocatorSizes_ov017_021d6984[var0].unknown_0_].CreateTypeA(var2, var1);
    }

    SaveTextureImageAllocationState((unsigned int*)(arg0->unknown_2a78_[0].unknown_0_));
    SaveTexturePaletteAllocationState((unsigned int*)(arg0->unknown_2a78_[0].unknown_28_));
    FrameAllocateTextureImageVRAM(0x20000, 0, 0);
    FrameAllocateTextureImageVRAM(0x20000, 0, 0);

    for (var0 = 0; gGameResourcesTextureArenaSizes_ov017_021d6924[var0].unknown_4_ != 0; var0++) {
        ((TextureArena*)(&arg0->unknown_2cc_[gGameResourcesTextureArenaSizes_ov017_021d6924[var0].unknown_0_]))->Initialize(gGameResourcesTextureArenaSizes_ov017_021d6924[var0].unknown_4_, gGameResourcesTextureArenaSizes_ov017_021d6924[var0].unknown_8_);
        if (var0 == 1) {
            SaveTextureImageAllocationState((unsigned int*)(arg0->unknown_2a78_[2].unknown_0_));
            SaveTexturePaletteAllocationState((unsigned int*)(arg0->unknown_2a78_[2].unknown_28_));
        }
    }

    SaveTextureImageAllocationState((unsigned int*)(arg0->unknown_2a78_[1].unknown_0_));
    SaveTexturePaletteAllocationState((unsigned int*)(arg0->unknown_2a78_[1].unknown_28_));

    for (int var3 = 0; var3 < 4; var3++) {
        InitPartyMemberSlotAllocators_020542b4(&arg0->unknown_12c8_[var3], &arg0->unknown_38_[var3 + 1], &arg0->unknown_2cc_[var3 + 1]);
        arg0->unknown_12c8_[var3].unknown_2_ = var3;
    }
}
