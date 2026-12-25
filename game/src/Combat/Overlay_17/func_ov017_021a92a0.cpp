#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/Brightness.h"


extern "C" void func_02012da4(AllocatorUnion*, void*);
extern AllocatorUnion gMainHeap_02114e20;

struct Struct_ov017_021a92a0 {
    unsigned char unknown_0_[0x24];
    int savedMainScreenLayers_24_;
    unsigned char unknown1_28_[0x264 - 0x28];
    SafeAllocator allocator_264_;
};

// USA: func_ov017_021a92a0
extern "C" ARM void func_ov017_021a92a0(struct Struct_ov017_021a92a0* arg0) {
    FontLoader_0208cb08* var0 = GetFontLoader_02094a00();
    ClearLoadedFontSet_02094b38(var0, 0x205);
    CancelFontLoad_02094ab0(var0);

    void* var1 = arg0->allocator_264_.GetSignedAllocator();
    if (var1 != NULL) {
        arg0->allocator_264_.Destroy();
        func_02012da4(&gMainHeap_02114e20, var1);
    }

    ClearFlags04(GetGameResources(), 0x40);
    *(volatile unsigned int*)0x4000000 = (*(volatile unsigned int*)0x4000000 & ~0x1f00) | (arg0->savedMainScreenLayers_24_ << 8);
}
