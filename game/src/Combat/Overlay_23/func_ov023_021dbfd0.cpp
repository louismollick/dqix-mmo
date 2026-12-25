#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_02075cdc;
extern "C" void InitOBJSPRSprite_02075cdc(struct Struct_02075cdc* sprite);

struct ItemInfoPanel_ov023_021dbfd0 {
    SafeAllocator layoutAllocator_0_;                  // 0x00
    SafeAllocator stringAllocator_14_;                  // 0x14
    SafeAllocator itemTextAllocator_28_;                  // 0x28
    SafeAllocator* pItemSpriteAllocator_3c_;                    // 0x3c
    SafeAllocator* pNextItemSpriteAllocator_40_;                    // 0x40
    SafeAllocator* pSpriteSetAllocator_44_;                    // 0x44
    unsigned char unknown_48_[0xc4 - 0x48];
    struct Struct_02075cdc* pItemSprite_c4_;    // 0xc4
    struct Struct_02075cdc* pNextItemSprite_c8_;    // 0xc8
};

struct Struct_ov023_021dbfd0_2 {
    unsigned char unknown_0_[0x38];
    int vramStart_38_;
    int paletteIndex_3c_;
    unsigned char unknown_40_[0x5e - 0x40];
    unsigned char isSubScreen_5e_;
};

// USA: AllocateItemInfoPanelBuffers_ov023_021dbfd0
extern "C" ARM void AllocateItemInfoPanelBuffers_ov023_021dbfd0(ItemInfoPanel_ov023_021dbfd0* panel, SafeAllocator* allocator) {
#if defined(jpn)
 enum {Enum_ov023_021dbfd0_1916=0x6f8};
#else
 enum {Enum_ov023_021dbfd0_1916=0x77c};
#endif
    if (allocator == NULL) return;

    panel->layoutAllocator_0_.CreateTypeA(allocator->Allocate(0xd33), 0xd33);
    panel->stringAllocator_14_.CreateTypeA(allocator->Allocate(0x4cc), 0x4cc);
    panel->itemTextAllocator_28_.CreateTypeA(allocator->Allocate(0x400), 0x400);

    panel->pItemSprite_c4_ = (struct Struct_02075cdc*)allocator->Allocate(0x70);
    panel->pNextItemSprite_c8_ = (struct Struct_02075cdc*)allocator->Allocate(0x70);
    panel->pItemSpriteAllocator_3c_ = (SafeAllocator*)allocator->Allocate(0x14);
    panel->pNextItemSpriteAllocator_40_ = (SafeAllocator*)allocator->Allocate(0x14);
    panel->pSpriteSetAllocator_44_ = (SafeAllocator*)allocator->Allocate(0x14);
    panel->pSpriteSetAllocator_44_->CreateTypeA(allocator->Allocate(0x180), 0x180);

    InitOBJSPRSprite_02075cdc(panel->pItemSprite_c4_);
    InitOBJSPRSprite_02075cdc(panel->pNextItemSprite_c8_);

    ((Struct_ov023_021dbfd0_2*)panel->pItemSprite_c4_)->isSubScreen_5e_ = *(signed char*)((char*)panel + Enum_ov023_021dbfd0_1916);
    ((Struct_ov023_021dbfd0_2*)panel->pItemSprite_c4_)->paletteIndex_3c_ = 0;
    ((Struct_ov023_021dbfd0_2*)panel->pNextItemSprite_c8_)->isSubScreen_5e_ = *(signed char*)((char*)panel + Enum_ov023_021dbfd0_1916);
    ((Struct_ov023_021dbfd0_2*)panel->pNextItemSprite_c8_)->vramStart_38_ = 0x120;
    ((Struct_ov023_021dbfd0_2*)panel->pNextItemSprite_c8_)->paletteIndex_3c_ = 1;

    panel->pItemSpriteAllocator_3c_->CreateTypeA(allocator->Allocate(0x280), 0x280);
    panel->pNextItemSpriteAllocator_40_->CreateTypeA(allocator->Allocate(0x280), 0x280);
}
