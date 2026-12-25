#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_021681c8_76 = 0x48 };
#else
enum { Enum_ov003_021681c8_76 = 0x4c };
#endif
#include "Memory/SafeAllocator.h"
#include "Combat/MapDisplay.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

struct TextWindowManager_0205cfd4;
struct StringTable_0201099c_14;

extern "C" void SaveMainBGControl_02074af4(void* save);
extern "C" void InitTextWindowManager_0205cfd4(struct TextWindowManager_0205cfd4* windowManager);
extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" void ResetLayout_ov023_021e20c0(void* layout);
extern "C" void func_ov003_02169658(void* arg0);

struct Struct_02000c9c_85 {
    unsigned char unknown_0_[0xe0];
};

struct Struct_ov003_021681c8 {
    SafeAllocator allocators_0_[5];
    unsigned char unknown_64_[0x1c];
    unsigned char unknown_80_[Enum_ov003_021681c8_76];
    unsigned char unknown_cc_[0x10];
    unsigned char unknown_dc_;
    unsigned char unknown_dd_;
    unsigned char unknown_de_[2];
    int savedMainScreenLayers_e0_;
    unsigned char unknown_e4_[0xbc];
    BGLayer_02020cb8 bgLayers_1a0_[2];
    Struct_02000c9c_85 textWindows_1e0_[3];
    char unknown_480_[0x54];
    int pMetatiles_4d4_;
    int pSpriteList_4d8_;
    int ticks_4dc_;
    unsigned char unknown_4e0_[8];
    unsigned char unknown_4e8_;
    unsigned char unknown_4e9_;
    unsigned char unknown_4ea_;
    unsigned char unknown_4eb_;
    unsigned char unknown_4ec_;
    unsigned char menuCursorIndex_4ed_;
    unsigned char digitCursorIndex_4ee_;
    unsigned char unknown_4ef_[4];
    unsigned char unknown_4f3_[4];
    unsigned char unknown_4f7_;
    int maxGoldAmount_4f8_;
    unsigned char unknown_4fc_[0xa3];
    unsigned char flags_59f_;
    int goldAmount_5a0_;
    unsigned char unknown_5a4_;
    unsigned char unknown_5a5_;
};

// USA: func_ov003_021681c8
extern "C" ARM void func_ov003_021681c8(Struct_ov003_021681c8* arg0) {
    arg0->unknown_dc_ = 0;
    arg0->unknown_dd_ = 0;
    SaveMainBGControl_02074af4(arg0->unknown_cc_);

    volatile unsigned int* var0 = (volatile unsigned int*)0x4000000;
    arg0->savedMainScreenLayers_e0_ = (*var0 & 0x1f00) >> 8;
    *var0 = (*var0 & ~0x1f00) | 0x100;

    arg0->allocators_0_[4].ResetAllocatorPointer();
    arg0->allocators_0_[3].ResetAllocatorPointer();
    arg0->allocators_0_[2].ResetAllocatorPointer();
    arg0->allocators_0_[1].ResetAllocatorPointer();
    arg0->allocators_0_[0].ResetAllocatorPointer();

    InitTextWindowManager_0205cfd4((struct TextWindowManager_0205cfd4*)arg0->unknown_e4_);
    for (int var1 = 0; var1 < 2; var1++) {
        ((BGLayer*)(&arg0->bgLayers_1a0_[var1]))->Reset();
    }
    for (int var2 = 0; var2 < 3; var2++) {
        InitTextWindow_0204c684(&arg0->textWindows_1e0_[var2]);
    }
    ((OBJSpriteSet*)(arg0->unknown_480_))->Reset();
    arg0->pMetatiles_4d4_ = 0;
    arg0->pSpriteList_4d8_ = 0;
    ((StringList*)((struct StringTable_0201099c_14*)arg0->unknown_64_))->Reset();
    ResetLayout_ov023_021e20c0(arg0->unknown_80_);

    arg0->ticks_4dc_ = 0;
    arg0->unknown_4ec_ = 0;
    arg0->unknown_4e8_ = 0;
    arg0->unknown_4e9_ = 0;
    arg0->unknown_4ea_ = 0;
    arg0->unknown_4eb_ = 0;
    arg0->menuCursorIndex_4ed_ = 0;
    arg0->digitCursorIndex_4ee_ = 0;
    for (int var3 = 0; var3 < 4; var3++) {
        arg0->unknown_4ef_[var3] = 0;
    }
    for (int var4 = 0; var4 < 4; var4++) {
        arg0->unknown_4f3_[var4] = 0;
    }
    arg0->maxGoldAmount_4f8_ = 0;
    arg0->goldAmount_5a0_ = 0;
    arg0->unknown_5a4_ = 0;
    arg0->unknown_5a5_ = 0;
    arg0->flags_59f_ = 0;
    func_ov003_02169658(arg0);
}
