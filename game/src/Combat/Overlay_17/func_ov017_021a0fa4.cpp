#include <globaldefs.h>
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"

extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);

extern AllocatorUnion gMainHeap_02114e20;

struct Struct_ov017_021d67a0 { int unknown_0_; int unknown_4_; };
struct Struct_ov017_021d67a4 { int unknown_0_; int unknown_4_; };
extern Struct_ov017_021d67a0 gLayoutAllocatorSizes_ov017_021d67a0[];
extern Struct_ov017_021d67a4 data_ov017_021d67a4[];

struct Struct_ov017_021d66e0 { int unknown_0_; int unknown_4_; int unknown_8_; };
extern Struct_ov017_021d66e0 gLayoutTextureArenaSizes_ov017_021d66e0[];
extern Struct_ov017_021d66e0 data_ov017_021d66e8[];
extern Struct_ov017_021d66e0 data_ov017_021d66e4[];
extern Struct_ov017_021d66e0 gLayoutTextureArenaSizes_ov017_021d67d0[];
extern Struct_ov017_021d66e0 data_ov017_021d67d8[];
extern Struct_ov017_021d66e0 data_ov017_021d67d4[];

#if defined(jpn)
enum { Enum_ov017_021a0fa4_10872 = 0x2868, Enum_ov017_021a0fa4_10960 = 0x28c0, Enum_ov017_021a0fa4_10920 = 0x2898, Enum_ov017_021a0fa4_3740 = 0xe4c, Enum_ov017_021a0fa4_3852 = 0xebc, Enum_ov017_021a0fa4_716 = 0x27c };
#else
enum { Enum_ov017_021a0fa4_10872 = 0x2a78, Enum_ov017_021a0fa4_10960 = 0x2ad0, Enum_ov017_021a0fa4_10920 = 0x2aa8, Enum_ov017_021a0fa4_3740 = 0xe9c, Enum_ov017_021a0fa4_3852 = 0xf0c, Enum_ov017_021a0fa4_716 = 0x2cc };
#endif

// USA: func_ov017_021a0fa4
extern "C" ARM void func_ov017_021a0fa4(char* arg0) {
    int var0;
    int var1;
    for (var0 = 0; (var1 = data_ov017_021d67a4[var0].unknown_0_) != 0; var0++) {
        void* var2 = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, var1);
        int var3 = gLayoutAllocatorSizes_ov017_021d67a0[var0].unknown_0_;
        SafeAllocator* var4 = (SafeAllocator*)(arg0 + 0x38 + var3 * 0x14);
        var4->CreateTypeA(var2, var1);
    }

    RestoreTextureImageAllocationState((const unsigned int*)((int*)(arg0 + Enum_ov017_021a0fa4_10872)));
    RestoreTexturePaletteAllocationState((const unsigned int*)((int*)(arg0 + Enum_ov017_021a0fa4_10960)));
    FrameAllocateTextureImageVRAM(0x20000, 0, 0);

    int var5;
    for (var0 = 0; (var5 = data_ov017_021d66e4[var0].unknown_0_) != 0; var0++) {
        int var6 = gLayoutTextureArenaSizes_ov017_021d66e0[var0].unknown_0_;
        int var7 = data_ov017_021d66e8[var0].unknown_0_;
        ((TextureArena*)((arg0 + Enum_ov017_021a0fa4_716) + var6 * 0x70))->Initialize(var5, var7);
    }

    RestoreTextureImageAllocationState((const unsigned int*)((int*)(arg0 + Enum_ov017_021a0fa4_10920)));

    for (var0 = 0; (var5 = data_ov017_021d67d4[var0].unknown_0_) != 0; var0++) {
        int var8 = gLayoutTextureArenaSizes_ov017_021d67d0[var0].unknown_0_;
        int var9 = data_ov017_021d67d8[var0].unknown_0_;
        ((TextureArena*)((arg0 + Enum_ov017_021a0fa4_716) + var8 * 0x70))->Initialize(var5, var9);
    }

    ((TextureArena*)(arg0 + Enum_ov017_021a0fa4_3740))->Initialize(0x8000, 0x400);
    ((TextureArena*)(arg0 + Enum_ov017_021a0fa4_3852))->Initialize(0x4000, 0x400);
}
