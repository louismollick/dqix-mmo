#include <globaldefs.h>

#include <std_library_functions.h>
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

struct EffectLoader_020dbd9c {
    char unknown_0_[0x10];
    int loadState_10_;
    unsigned char isPlaying_14_;
};

struct Struct_ov006_02154614_2 {
    char unknown_0_[0x774];
    unsigned short flags_774_;
    char unknown_776_[0x7];
    signed char unknown_77d_;
    char unknown_77e_[0x1d];
    unsigned char unknown_79b_0_ : 1;
    unsigned char unknown_79b_1_ : 1;
};

struct Struct_ov006_02156e54 {
    char unknown_0_[0x7c];
};

struct Struct_ov006_021537d0 {
    short recipeId_0_;
};

struct Struct_ov006_021555b0 {
    short unknown_0_;
    unsigned short isMade_2_0_ : 1;
    unsigned short isKnown_2_1_ : 1;
    unsigned short unknown_2_2_ : 14;
};

struct Struct_ov006_02154614 {
#if !defined(jpn)
    char unknown_0_[3][0x80];
#endif
    SafeAllocator* unknown_180_;
    SafeAllocator* pItemDataAllocator_184_;
    SafeAllocator* pNextItemDataAllocator_188_;
    SafeAllocator unknown_18c_;
    void* unknown_1a0_;
    void* unknown_1a4_;
    unsigned char* pIngredientHeldCounts_1a8_;
    void* pItemNames_1ac_;
    void* pStringList_1b0_;
    Struct_ov006_021537d0* pShownRecipe_1b4_;
    Struct_ov006_021537d0* pRequestedRecipe_1b8_;
    int unknown_1bc_;
    Struct_ov006_021555b0* pRecipeState_1c0_;
    unsigned char* unknown_1c4_;
    void* unknown_1c8_;
    void* unknown_1cc_;
    void* unknown_1d0_;
    void* unknown_1d4_;
    void* pShownItemData_1d8_;
    void* pLoadedItemData_1dc_;
    void* unknown_1e0_;
    char unknown_1e4_[0x54];
    Object3D unknown_238_;
    Object3D potObject_2e4_;
    Object3D unknown_390_;
    Object3D effectObject_43c_;
    Object3D itemPositionObject_4e8_;
    char unknown_594_[0x38];
    char unknown_5cc_[0x2c8];
    Struct_ov006_02156e54 itemSprites_894_[4];
    SafeAllocator unknown_a84_[4];
    int loadTaskId_ad4_;
    int bgLoadTaskId_ad8_;
    unsigned char unknown_adc_;
    unsigned char unknown_add_;
    unsigned char itemInfoLoadStep_ade_;
    unsigned char bgLoadStep_adf_;
    unsigned char unknown_ae0_;
    unsigned char animationStep_ae1_;
    unsigned short flags_ae2_;
    Struct_ov006_02154614_2 itemInfoPanel_ae4_;
    SafeAllocator* unknown_1280_;
    SafeAllocator* unknown_1284_;
    char itemTable_1288_[0x18];
    EffectLoader_020dbd9c unknown_12a0_;
    short ingredientId_12b8_;
    signed char itemCategory_12ba_;
    unsigned char unknown_12bb_;
    unsigned char unknown_12bc_;
    unsigned char unknown_12bd_;
};

struct MenuLayout_0207fc6c;

typedef void (Struct_ov006_02154614::*Type_02000c9c_7)();
struct Struct_ov006_0215ff94 { Type_02000c9c_7 unknown_0_[3]; };
extern struct Struct_ov006_0215ff94 gInitialKrakPotMainScreenStateMethods_ov006_0215ff94;
extern Type_02000c9c_7 gNullMemberFunctionPointer_020e6d5c;

extern "C" void LoadKrakPotMainScreenBG_ov006_02156bd8(Struct_ov006_02154614* krakPotMainScreen);
extern "C" void UpdateMenuLayoutWindows_0207fc6c(MenuLayout_0207fc6c* menuLayout, int ticks);
extern "C" void FinishItemSpriteLoads_ov006_02156fdc(Struct_ov006_02154614* krakPotMainScreen);
extern "C" void func_ov006_02156d70(Struct_ov006_02154614* arg0);
extern "C" void UpdateKrakPotAnimations_ov006_02155068(Struct_ov006_02154614* krakPotMainScreen);

// USA: func_ov006_021549ac
extern "C" ARM void func_ov006_021549ac(Struct_ov006_02154614* arg0, int arg1) {
    LoadKrakPotMainScreenBG_ov006_02156bd8(arg0);
    MenuLayout_0207fc6c* var0 = (MenuLayout_0207fc6c*)arg0->unknown_1d4_;
    if (var0 != 0)
        UpdateMenuLayoutWindows_0207fc6c(var0, arg1);
    FinishItemSpriteLoads_ov006_02156fdc(arg0);
    func_ov006_02156d70(arg0);
    struct Struct_ov006_0215ff94 var1;
    var1 = gInitialKrakPotMainScreenStateMethods_ov006_0215ff94;
    var1.unknown_0_[2] = gNullMemberFunctionPointer_020e6d5c;
    if (var1.unknown_0_[arg0->unknown_adc_] != 0) {
        (arg0->*var1.unknown_0_[arg0->unknown_adc_])();
        UpdateKrakPotAnimations_ov006_02155068(arg0);
    }
}
