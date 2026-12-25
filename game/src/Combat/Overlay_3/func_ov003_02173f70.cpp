#include <globaldefs.h>
#include "Combat/BattleHeapOwner.h"
#include "Graphics/OBJSpriteSet.h"
extern "C" void InitYesNoWindow_020e2490(YesNoWindow_020e2490*, int, int, void*, SafeAllocator*, int, unsigned char);
extern unsigned int data_ov003_02180cc8[2];


// USA: func_ov003_02173f70
extern "C" ARM void func_ov003_02173f70(Struct_ov003_02173f70* arg0, SafeAllocator* arg1) {
    if (arg1 != NULL) {
        arg0->unknown_4_ = static_cast<SafeAllocator*>(arg1->Allocate(0x78));
        arg0->unknown_830_ = static_cast<Sprite_02043368_2*>(arg1->Allocate(0x528));
        arg0->unknown_89c_ = static_cast<MenuLayout_0207f7f0*>(arg1->Allocate(sizeof(MenuLayout_0207f7f0)));
        arg0->unknown_82c_ = static_cast<SpriteAnimationList_02043368*>(arg1->Allocate(8));
        arg0->unknown_0_ = static_cast<YesNoWindow_020e2490*>(arg1->Allocate(0x24));
        InitYesNoWindow_020e2490(arg0->unknown_0_, 0, 1, arg0->unknown_82c_, arg1, 4, 0x40);
        static unsigned int sizes[6] = {0, 0x2800, 0x1e00, 0x400, 0x9800, 0x6000};
        if (!(data_ov003_02180cc8[1] & 1)) {
            sizes[0] = 0x16a66;
            data_ov003_02180cc8[1] |= 1;
        }
        for (unsigned char var0 = 0; var0 < 6; ++var0) {
            unsigned int var1 = sizes[var0];
            SafeAllocator* var2 = &arg0->unknown_4_[var0];
            var2->ResetAllocatorPointer();
            var2->CreateTypeA(arg1->Allocate(var1), var1);
            var2->Reset();
        }
        ResetMenuLayout_0207f84c(arg0->unknown_89c_);
        MenuLayout_0207f7f0* var3 = arg0->unknown_89c_;
        var3->pBGLayers_2c_ = arg0->unknown_8a0_;
        var3->bgLayerCount_38_ = 2;
        SetMenuLayoutWindowArray_0207f7f0(arg0->unknown_89c_, arg0->unknown_8e0_, 8);
        arg0->unknown_89c_->windowBGIndex_3a_ = 2;
        for (unsigned char var4 = 0; var4 < 0x21; ++var4)
            ((OBJSpriteSet::Metatile*)(&arg0->unknown_830_[var4]))->Reset();
        arg0->unknown_828_ = 0;
        arg0->unknown_818_ = arg0->unknown_830_;
        arg0->unknown_824_ = 0x21;
        arg0->unknown_814_ = arg0->unknown_82c_;
    }
}

