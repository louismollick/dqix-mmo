#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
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
    char unknown_0_[R(0x6f0,0x774)];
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

extern "C" void ReleaseItemInfoPanel_ov023_021dc354(Struct_ov006_02154614_2* panel);
extern "C" void ResetItemSprites_ov006_02156e54(Struct_ov006_02154614* krakPotMainScreen);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
extern "C" void ResetEffectLoader_020dbebc(void* effectLoader);
extern "C" void func_ov006_02154614(Struct_ov006_02154614* arg0);

// USA: func_ov006_021547c8
extern "C" ARM void func_ov006_021547c8(Struct_ov006_02154614* arg0) {
    ReleaseItemInfoPanel_ov023_021dc354(&arg0->itemInfoPanel_ae4_);
    ResetItemSprites_ov006_02156e54(arg0);
    BackgroundLoader* var0 = BackgroundLoader::GetInstance();
    if (arg0->loadTaskId_ad4_ >= 0) {
        var0->RemoveTask(arg0->loadTaskId_ad4_);
        arg0->loadTaskId_ad4_ = -1;
    }
    if (arg0->bgLoadTaskId_ad8_ >= 0) {
        var0->RemoveTask(arg0->bgLoadTaskId_ad8_);
        arg0->bgLoadTaskId_ad8_ = -1;
    }
    if (arg0->unknown_18c_.GetSignedAllocator() != 0)
        arg0->unknown_18c_.Destroy();
    SafeAllocator* var1[7] = {0};
    var1[0] = arg0->pItemDataAllocator_184_;
    var1[1] = arg0->pNextItemDataAllocator_188_;
    var1[2] = arg0->pItemDataAllocator_184_;
    var1[3] = arg0->pNextItemDataAllocator_188_;
    var1[4] = arg0->unknown_1280_;
    var1[5] = arg0->unknown_1284_;
    for (unsigned char var2 = 0; var1[var2] != 0; var2++) {
        if (var1[var2]->GetSignedAllocator() != 0)
            var1[var2]->Destroy();
    }
    for (unsigned char var3 = 0; var3 < 6; var3++) {
        if (arg0->unknown_180_[var3].GetSignedAllocator() != 0)
            arg0->unknown_180_[var3].Destroy();
    }
    for (unsigned char var4 = 0; var4 < 4; var4++) {
        if (arg0->unknown_a84_[var4].GetSignedAllocator() != 0)
            arg0->unknown_a84_[var4].Destroy();
    }
    if (arg0->unknown_1a0_ != 0) {
        GameState* var5 = GameState::GetInstance();
        SetCamera_020100c4(var5, (int)arg0->unknown_1a0_);
        arg0->unknown_1a0_ = 0;
    }
    if (!(arg0->flags_ae2_ & 8)) {
        arg0->unknown_238_.Destroy();
        arg0->potObject_2e4_.Destroy();
        arg0->unknown_390_.Destroy();
        arg0->effectObject_43c_.Destroy();
        arg0->itemPositionObject_4e8_.Destroy();
    }
    ResetEffectLoader_020dbebc(&arg0->unknown_12a0_);
    func_ov006_02154614(arg0);
}
