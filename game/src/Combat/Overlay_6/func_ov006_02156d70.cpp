#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov006_02156d70_1908 = 0x6f0 };
#else
enum { Enum_ov006_02156d70_1908 = 0x774 };
#endif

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
    char unknown_0_[Enum_ov006_02156d70_1908];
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

struct EffectParams_02078398_2;
struct Struct_020dbfa4;

struct Struct_ov006_02156d70 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};

struct Struct_ov006_02156d70_2 {
    char unknown_0_[0x11];
    unsigned char unknown_11_;
    short unknown_12_;
    char unknown_14_[0x2c - 0x14];
    Struct_ov006_02156d70 unknown_2c_;
    char unknown_38_[0x44 - 0x38];
    Struct_ov006_02156d70 unknown_44_;
};

extern "C" void UpdateEffectLoader_020dbdc0(EffectLoader_020dbd9c* effectLoader);
extern "C" void InitEffectParams_02078484(EffectParams_02078398_2* params);
extern "C" void PlayLoadedEffect_020dbfa4(Struct_020dbfa4* effectLoader, int effectParams);

extern char data_ov006_02160089[];
extern char data_ov006_02160092[];

// USA: func_ov006_02156d70
extern "C" ARM void func_ov006_02156d70(Struct_ov006_02154614* arg0) {
    UpdateEffectLoader_020dbdc0(&arg0->unknown_12a0_);
    if (arg0->unknown_12a0_.isPlaying_14_ == 0 && arg0->unknown_12bc_ != 0) {
        Struct_ov006_02156d70_2 var0;
        InitEffectParams_02078484((EffectParams_02078398_2*)&var0);
        var0.unknown_11_ &= ~4;
        var0.unknown_12_ = 0;
        if (arg0->unknown_12bc_ == 1 || arg0->unknown_12bc_ == 2) {
            strcpy(var0.unknown_0_, data_ov006_02160089);
            arg0->unknown_12bc_ = 2;
        } else {
            strcpy(var0.unknown_0_, data_ov006_02160092);
            arg0->unknown_12bc_ = 0;
        }
        var0.unknown_44_.unknown_0_ = 0x10a;
        var0.unknown_44_.unknown_4_ = 0x10a;
        var0.unknown_44_.unknown_8_ = 0x10a;
        var0.unknown_2c_.unknown_0_ = -0x41;
        var0.unknown_2c_.unknown_4_ = -0xaac;
        var0.unknown_2c_.unknown_8_ = 0x4526;
        PlayLoadedEffect_020dbfa4((Struct_020dbfa4*)&arg0->unknown_12a0_, (int)&var0);
    }
}
