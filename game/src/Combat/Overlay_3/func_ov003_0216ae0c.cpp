#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
enum { Enum_ov003_0216ae0c_4708 = 0x10f4 };
enum { Enum_ov003_0216ae0c_4800 = 0x1150 };
enum { Enum_ov003_0216ae0c_4716 = 0x10fc };
enum { Enum_ov003_0216ae0c_4816 = 0x1160 };
enum { Enum_ov003_0216ae0c_4812 = 0x115c };
#else
enum { Enum_ov003_0216ae0c_4708 = 0x1264 };
enum { Enum_ov003_0216ae0c_4800 = 0x12c0 };
enum { Enum_ov003_0216ae0c_4716 = 0x126c };
enum { Enum_ov003_0216ae0c_4816 = 0x12d0 };
enum { Enum_ov003_0216ae0c_4812 = 0x12cc };
#endif

struct TextWindowManager_0205cfd4;
extern "C" ARM void InitTextWindowManager_0205cfd4(struct TextWindowManager_0205cfd4* windowManager);
struct BGLayer_02020cb8;
extern "C" void InitTextWindow_0204c684(void* textWindow);
struct Sprite_02043368_2;
struct SpriteAnimationList_02043368;

struct Struct_ov003_0216ae0c {
    char unknown_0_[Enum_ov003_0216ae0c_4708];
    void* pMetatiles_1264_;
    void* pSpriteList_1268_;
    char unknown_126c_[Enum_ov003_0216ae0c_4800 - Enum_ov003_0216ae0c_4716];
    void* pWindowManager_12c0_;
    void* pBGLayers_12c4_;
    void* pTextWindows_12c8_;
    char unknown_12cc_[Enum_ov003_0216ae0c_4816 - Enum_ov003_0216ae0c_4812];
    SafeAllocator* pAllocator_12d0_;
};

// USA: AllocateInnReceptionBuffers_ov003_0216ae0c
extern "C" ARM void AllocateInnReceptionBuffers_ov003_0216ae0c(void* receptionAddress, SafeAllocator* allocator) {
    if (allocator == 0) return;
    struct Struct_ov003_0216ae0c* reception = (struct Struct_ov003_0216ae0c*)receptionAddress;

    reception->pAllocator_12d0_ = allocator;
    reception->pWindowManager_12c0_ = reception->pAllocator_12d0_->Allocate(0xbc);
    reception->pBGLayers_12c4_ = reception->pAllocator_12d0_->Allocate(0x40);
    reception->pTextWindows_12c8_ = reception->pAllocator_12d0_->Allocate(0xe0);
    InitTextWindowManager_0205cfd4((struct TextWindowManager_0205cfd4*)reception->pWindowManager_12c0_);

    for (int i = 0; i < 2; i++) {
        ((BGLayer*)((struct BGLayer_02020cb8*)((char*)reception->pBGLayers_12c4_ + i * 0x20)))->Reset();
    }
    for (int i = 0; i < 1; i++) {
        InitTextWindow_0204c684((char*)reception->pTextWindows_12c8_ + i * 0xe0);
    }

    reception->pMetatiles_1264_ = reception->pAllocator_12d0_->Allocate(0x258);
    reception->pSpriteList_1268_ = reception->pAllocator_12d0_->Allocate(8);

    for (int i = 0; i < 0xf; i++) {
        ((OBJSpriteSet::Metatile*)((struct Sprite_02043368_2*)((char*)reception->pMetatiles_1264_ + i * 0x28)))->Reset();
    }
    ((OBJSpriteSet::List*)((struct SpriteAnimationList_02043368*)reception->pSpriteList_1268_))->Reset();
}
