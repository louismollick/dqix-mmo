#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Combat/MapDisplay.h"
#include "Graphics/OBJSpriteSet.h"

struct SpriteAnimationList_02043368;
struct YesNoWindow_020e2490;

extern "C" void InitYesNoWindow_020e2490(YesNoWindow_020e2490* yesNoWindow, int isSubScreen, int displayWindowIndex, void* spriteList, SafeAllocator* allocator, int maxSpriteCount, unsigned char firstOAMIndex);

struct Struct_ov003_02158a84 {
    SafeAllocator unknown_0_;
    SafeAllocator unknown_14_;
    SafeAllocator unknown_28_;
    SafeAllocator unknown_3c_;
    SafeAllocator unknown_50_;
    char unknown_64_[0xec - 0x64];
    Sprite_02043368_2* unknown_ec_;
    SpriteAnimationList_02043368* unknown_f0_;
    char unknown_f4_[0x570 - 0xf4];
    YesNoWindow_020e2490* unknown_570_;
};

// USA: func_ov003_02158a84
extern "C" ARM void func_ov003_02158a84(Struct_ov003_02158a84* arg0, SafeAllocator* arg1) {
    if (arg1 == NULL) {
        return;
    }
    arg0->unknown_0_.CreateTypeA(arg1->Allocate(0x4000), 0x4000);
    arg0->unknown_14_.CreateTypeA(arg1->Allocate(0x7000), 0x7000);
    arg0->unknown_28_.CreateTypeA(arg1->Allocate(0x8000), 0x8000);
    arg0->unknown_3c_.CreateTypeA(arg1->Allocate(0x800), 0x800);
    arg0->unknown_50_.CreateTypeA(arg1->Allocate(0x200), 0x200);
    arg0->unknown_ec_ = (Sprite_02043368_2*)arg1->Allocate(0x230);
    for (int var0 = 0; var0 < 14; var0++) {
        ((OBJSpriteSet::Metatile*)(&arg0->unknown_ec_[var0]))->Reset();
    }
    arg0->unknown_f0_ = (SpriteAnimationList_02043368*)arg1->Allocate(8);
    ((OBJSpriteSet::List*)(arg0->unknown_f0_))->Reset();
    arg0->unknown_50_.Reset();
    arg0->unknown_570_ = (YesNoWindow_020e2490*)arg0->unknown_50_.Allocate(0x24);
#if defined(jpn)
    InitYesNoWindow_020e2490(arg0->unknown_570_, 0, 1, arg0->unknown_f0_, &arg0->unknown_50_, 3, 0x40);
#else
    InitYesNoWindow_020e2490(arg0->unknown_570_, 0, 1, arg0->unknown_f0_, &arg0->unknown_50_, 4, 0x40);
#endif
}
