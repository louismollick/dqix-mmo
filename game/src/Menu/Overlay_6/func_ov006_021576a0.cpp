#include "Combat/MenuNodeChain.h"
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define R(j, u) (j)
#else
#define R(j, u) (u)
#endif

struct Struct_ov006_02154348;
struct Struct_ov006_021576a0 {
#if defined(jpn)
    char unknown_0_[0x24];
#else
    char unknown1_0_[0x1a4];
#endif
    void* pCharacterData_1a4_;
    char unknown_1a8_[4];
    void* pItemNames_1ac_;
    void* pStringList_1b0_;
};
struct Struct_ov006_021576a0_2 {
    short recipeId_0_;
    unsigned short isMade_2_0_ : 1;
    unsigned short isKnown_2_1_ : 1;
    unsigned short unknown_2_2_ : 14;
};
struct Struct_ov006_021576a0_3 {
    char unknown_0_[0x3e];
    unsigned char unknown_3e_;
    inline unsigned char inline_ov006_021576a0() { return unknown_3e_ = 1; }
};
struct Struct_ov006_021576a0_4 {
    char unknown_0_[0xc];
    Struct_ov006_021576a0_3* pLayout_c_;
};
struct Struct_ov006_021576a0_5 {
#if !defined(jpn)
    char unknown_0_[4];
    unsigned char** pRowNames_4_;
#endif
    void* pCharacterData_8_;
    SafeAllocator* pAllocators_c_;
    Struct_ov006_02154348* pKrakPotMainScreen_10_;
    MenuLayout_0207f7f0* pMenuLayout_14_;
    Struct_ov006_021576a0_4* pYesNoWindow_18_;
    char (*pBGLayers_1c_)[0x20];
    char (*pTextWindows_20_)[0xe0];
    char (*pMetatiles_24_)[0x28];
    void* pSpriteList_28_;
    char unknown_2c_[0xc];
    Struct_ov006_021576a0_2* pRecipeStates_38_;
    char unknown_3c_[0xc];
    short** pItemIds_48_;
    unsigned char** pItemCounts_4c_;
    unsigned short* pEntryCounts_50_;
#if defined(jpn)
    char unknown1_4c_[0x100];
#else
    char unknown_54_[0x104];
#endif
    char stringList_158_[0x18];
#if defined(jpn)
    char itemNames_170_[0x230];
#else
    char itemNames_170_[0x224];
#endif
    unsigned short flags_394_;
};
extern "C" {
extern unsigned short gKrakPotItemListCapacities_ov006_0215fffe[];
extern unsigned int data_ov006_02160054[];
void* memcpy(void*, const void*, unsigned int);
void* memset(void*, int, unsigned int);
void InitYesNoWindow_020e2490(void*, int, int, void*, SafeAllocator*, int, int);
void InitTextWindow_0204c684(void*);
void func_ov006_02154614(void*);
void func_ov006_02154348(Struct_ov006_02154348*, SafeAllocator*, void*);
void func_ov006_021553a8(void*);
void func_020ac234(Struct_ov006_021576a0_2*);
}
extern "C" ARM void AllocateKrakPotMenuBuffers_ov006_021576a0(Struct_ov006_021576a0_5* menu, SafeAllocator* allocator, void* characterData)
{
    unsigned short listCapacities[9];
    memcpy(listCapacities, gKrakPotItemListCapacities_ov006_0215fffe, 0x12);
    menu->pItemIds_48_ = (short**)allocator->Allocate(0x24);
    menu->pItemCounts_4c_ = (unsigned char**)allocator->Allocate(0x24);
    menu->pEntryCounts_50_ = (unsigned short*)allocator->Allocate(0x12);
    for (unsigned char i = 0; i < 9; i++) {
        unsigned int capacity = listCapacities[i];
        menu->pItemIds_48_[i] = (short*)allocator->Allocate(capacity * 2);
        menu->pItemCounts_4c_[i] = (unsigned char*)allocator->Allocate(capacity);
        memset(menu->pItemIds_48_[i], -1, capacity * 2);
        memset(menu->pItemCounts_4c_[i], 0, capacity);
        menu->pEntryCounts_50_[i] = 0;
    }
    menu->pCharacterData_8_ = allocator->Allocate(0x4000);
    menu->pAllocators_c_ = (SafeAllocator*)allocator->Allocate(0xc8);
    menu->pMenuLayout_14_ = static_cast<MenuLayout_0207f7f0*>(allocator->Allocate(R(0x34, 0x40)));
    menu->pBGLayers_1c_ = (char (*)[0x20])allocator->Allocate(0x40);
    menu->pTextWindows_20_ = (char (*)[0xe0])allocator->Allocate(0x620);
    menu->pMetatiles_24_ = (char (*)[0x28])allocator->Allocate(0x488);
    menu->pSpriteList_28_ = allocator->Allocate(8);
    menu->pKrakPotMainScreen_10_ = (Struct_ov006_02154348*)allocator->Allocate(R(0x10bc, 0x12c0));
    menu->pRecipeStates_38_ = (Struct_ov006_021576a0_2*)allocator->Allocate(0x75c);
    menu->pYesNoWindow_18_ = (Struct_ov006_021576a0_4*)allocator->Allocate(0x24);
    InitYesNoWindow_020e2490(menu->pYesNoWindow_18_, 1, 1, menu->pSpriteList_28_, allocator, R(3, 4), 0x40);
    Struct_ov006_021576a0_3* yesNoLayout = menu->pYesNoWindow_18_->pLayout_c_;
    yesNoLayout->inline_ov006_021576a0();
    for (unsigned char i = 0; i < 10; i++) {
        menu->pAllocators_c_[i].ResetAllocatorPointer();
        unsigned int allocatorSize = data_ov006_02160054[i];
        menu->pAllocators_c_[i].CreateTypeA(allocator->Allocate(allocatorSize), allocatorSize);
        menu->pAllocators_c_[i].Reset();
    }
    ResetMenuLayout_0207f84c(menu->pMenuLayout_14_);
    for (unsigned char i = 0; i < 2; i++) ((BGLayer*)(menu->pBGLayers_1c_[i]))->Reset();
    for (unsigned char i = 0; i < 7; i++) InitTextWindow_0204c684(menu->pTextWindows_20_[i]);
    for (unsigned char i = 0; i < 29; i++) ((OBJSpriteSet::Metatile*)(menu->pMetatiles_24_[i]))->Reset();
    for (unsigned short i = 0; i < 471; i++) {
        Struct_ov006_021576a0_2* recipeState = &menu->pRecipeStates_38_[i];
        recipeState->recipeId_0_ = -1;
        recipeState->isMade_2_0_ = 0;
        recipeState->isKnown_2_1_ = 0;
        recipeState->unknown_2_2_ = 0;
    }
    func_ov006_02154614(menu->pKrakPotMainScreen_10_);
    func_ov006_02154348(menu->pKrakPotMainScreen_10_, allocator, characterData);
    ((Struct_ov006_021576a0*)menu->pKrakPotMainScreen_10_)->pCharacterData_1a4_ = menu->pCharacterData_8_;
    ((Struct_ov006_021576a0*)menu->pKrakPotMainScreen_10_)->pItemNames_1ac_ = menu->itemNames_170_;
    ((Struct_ov006_021576a0*)menu->pKrakPotMainScreen_10_)->pStringList_1b0_ = menu->stringList_158_;
    if (menu->flags_394_ & 2) func_ov006_021553a8(menu->pKrakPotMainScreen_10_);
    func_020ac234(menu->pRecipeStates_38_);
#if !defined(jpn)
    menu->pRowNames_4_ = (unsigned char**)allocator->Allocate(0x40);
    for (int i = 0; i < 16; i++) {
        menu->pRowNames_4_[i] = (unsigned char*)allocator->Allocate(0x80);
        memset(menu->pRowNames_4_[i], 0, 0x80);
    }
#endif
}
