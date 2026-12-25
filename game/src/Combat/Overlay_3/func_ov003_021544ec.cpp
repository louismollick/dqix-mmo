#include "Combat/MenuNodeChain.h"
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"

struct YesNoWindow_020e2490;
extern "C" void InitYesNoWindow_020e2490(struct YesNoWindow_020e2490* yesNoWindow, int isSubScreen, int displayWindowIndex, void* spriteList, SafeAllocator* allocator, int maxSpriteCount, unsigned char firstOAMIndex);
struct BGLayer_02020cb8;
extern "C" void InitTextWindow_0204c684(void*);
struct Sprite_02043368_2;

struct Struct_ov003_021544ec {
    char unknown_0_[4];
    void* pStringList_4_;
    void* pLevelEntries_8_;
    void* pLayout_c_;
    char unknown_10_[0x59 - 0x10];
    signed char memberIndex_59_;
};
extern "C" void func_ov003_0215376c(struct Struct_ov003_021544ec* arg0);
extern "C" void func_ov003_021536e0(struct Struct_ov003_021544ec* arg0, SafeAllocator* arg1);

struct Struct_ov003_0217f320 {
    unsigned int allocatorSizes_0_[8];
};
extern Struct_ov003_0217f320 gAbbeyAllocatorSizes_ov003_0217f320;

struct Struct_ov003_021544ec_2 {
    SafeAllocator* pAllocators_0_;
    struct Struct_ov003_021544ec* pVocationDisplay_4_;
    char unknown_8_[4];
    void* pCharacterData_c_;
    struct BGLayer_02020cb8* pBGLayers_10_;
    char* pWindows_14_;
    MenuLayout_0207f7f0* pMenuLayout_18_;
    struct YesNoWindow_020e2490* pYesNoWindow_1c_;
    int* pVocations_20_;
    struct Sprite_02043368_2* pMetatiles_24_;
    void* pSpriteList_28_;
    char unknown_2c_[0x90 - 0x2c];
    char levelEntries_90_[0xfc - 0x90];
    char vocationTexts_fc_[0x114 - 0xfc];
    char layout_114_[1];
};

#if defined(jpn)
enum { Enum_ov003_021544ec_128 = 0x68, Enum_ov003_021544ec_4 = 3 };
#else
enum { Enum_ov003_021544ec_128 = 0x80, Enum_ov003_021544ec_4 = 4 };
#endif

// USA: AllocateAbbeyMenuBuffers_ov003_021544ec
extern "C" ARM void AllocateAbbeyMenuBuffers_ov003_021544ec(struct Struct_ov003_021544ec_2* abbey, SafeAllocator* allocator) {
    if (allocator != 0) {
        abbey->pAllocators_0_ = (SafeAllocator*)allocator->Allocate(0xa0);
        abbey->pVocationDisplay_4_ = (struct Struct_ov003_021544ec*)allocator->Allocate(0x60);
        abbey->pCharacterData_c_ = allocator->Allocate(0x4c00);
        abbey->pBGLayers_10_ = (struct BGLayer_02020cb8*)allocator->Allocate(0x40);
        abbey->pWindows_14_ = (char*)allocator->Allocate(0x2a0);
        abbey->pMenuLayout_18_ = static_cast<MenuLayout_0207f7f0*>(allocator->Allocate(Enum_ov003_021544ec_128));
        abbey->pVocations_20_ = (int*)allocator->Allocate(0x30);
        abbey->pMetatiles_24_ = (struct Sprite_02043368_2*)allocator->Allocate(0x190);
        abbey->pSpriteList_28_ = allocator->Allocate(8);
        abbey->pYesNoWindow_1c_ = (struct YesNoWindow_020e2490*)allocator->Allocate(0x24);
        InitYesNoWindow_020e2490(abbey->pYesNoWindow_1c_, 0, 1, abbey->pSpriteList_28_, allocator, Enum_ov003_021544ec_4, 0x40);

        Struct_ov003_0217f320 allocatorSizes = gAbbeyAllocatorSizes_ov003_0217f320;
        for (unsigned char i = 0; i < 8; i++) {
            SafeAllocator* allocators = abbey->pAllocators_0_;
            unsigned int allocatorSize = allocatorSizes.allocatorSizes_0_[i];
            allocators[i].ResetAllocatorPointer();
            allocators[i].CreateTypeA(allocator->Allocate(allocatorSize), allocatorSize);
            allocators[i].Reset();
        }
        for (unsigned char i = 0; i < 2; i++) {
            ((BGLayer*)((struct BGLayer_02020cb8*)((char*)abbey->pBGLayers_10_ + i * 0x20)))->Reset();
        }
        for (unsigned char i = 0; i < 3; i++) {
            InitTextWindow_0204c684(abbey->pWindows_14_ + i * 0xe0);
        }
        ResetMenuLayout_0207f84c(abbey->pMenuLayout_18_);
        for (unsigned char i = 0; i < 12; i++) {
            abbey->pVocations_20_[i] = 0;
        }
        for (unsigned char i = 0; i < 10; i++) {
            ((OBJSpriteSet::Metatile*)((struct Sprite_02043368_2*)((char*)abbey->pMetatiles_24_ + i * 0x28)))->Reset();
        }
        GameState::GetInstance();
        struct Struct_ov003_021544ec* vocationDisplay = abbey->pVocationDisplay_4_;
        func_ov003_0215376c(vocationDisplay);
        func_ov003_021536e0(vocationDisplay, allocator);
        vocationDisplay->pLevelEntries_8_ = abbey->levelEntries_90_;
        vocationDisplay->pStringList_4_ = abbey->vocationTexts_fc_;
        vocationDisplay->pLayout_c_ = abbey->layout_114_;
        vocationDisplay->memberIndex_59_ = -1;
    }
}
