#include <globaldefs.h>

#include <std_library_functions.h>
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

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

extern "C" void* GetResources_0200fb8c(int* gameState);
extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205ebfc(void* manager, int soundEffectIndex, int handle);
extern "C" void UnloadExtraSoundSet_0205ebec(void* manager);

extern char gSoundEffectManager_02108760[];
extern char data_ov006_02160080[];
extern char data_ov006_02160087[];
extern char data_ov006_02160089[];
extern char gAlchemyAnimationName_ov006_0216008b[];
extern char data_ov006_02160092[];
extern char data_ov006_02160094[];
extern char gAlchemyOutAnimationName_ov006_02160096[];
extern char data_ov006_0216009e[];
extern char gJoyAnimationName_ov006_021600a0[];
extern char gStandAnimationName_ov006_021600a9[];

// USA: UpdateKrakPotAnimations_ov006_02155068
extern "C" ARM void UpdateKrakPotAnimations_ov006_02155068(Struct_ov006_02154614* krakPotMainScreen) {
    unsigned int* gameResources = (unsigned int*)GetResources_0200fb8c((int*)GameState::GetInstance());
    unsigned short flags = krakPotMainScreen->flags_ae2_;
    if (flags & 0x2000) {
        SetFlags04((GameResources*)gameResources, 0x2000);
        krakPotMainScreen->itemPositionObject_4e8_.MaybeSetRegularAnimation(data_ov006_02160080, 9);
        krakPotMainScreen->itemPositionObject_4e8_.EnableFlag(0x1000);
        return;
    }
    if (flags & 0x80) {
        if (krakPotMainScreen->animationStep_ae1_ == 0) {
            LoadExtraSoundSet_0205ebc0(gSoundEffectManager_02108760, 0x7a, 0x7a);
            PlayExtraSoundEffect_0205ebfc(gSoundEffectManager_02108760, 0, 0);
            krakPotMainScreen->potObject_2e4_.MaybeSetRegularAnimation(data_ov006_02160080, 1);
            krakPotMainScreen->effectObject_43c_.MaybeSetRegularAnimation(data_ov006_02160087, 1);
            krakPotMainScreen->itemPositionObject_4e8_.MaybeSetRegularAnimation(data_ov006_02160080, 9);
            krakPotMainScreen->itemPositionObject_4e8_.DisableFlag(0x1000);
        } else if (krakPotMainScreen->animationStep_ae1_ >= 1 && krakPotMainScreen->potObject_2e4_.HasAnimationStopped()) {
            krakPotMainScreen->animationStep_ae1_ = 0;
            krakPotMainScreen->flags_ae2_ &= ~0x80;
            krakPotMainScreen->effectObject_43c_.MaybeSetRegularAnimation(data_ov006_02160089, 1);
            krakPotMainScreen->potObject_2e4_.MaybeSetRegularAnimation(gAlchemyAnimationName_ov006_0216008b, 0);
            krakPotMainScreen->itemPositionObject_4e8_.StopCurrentAnimation();
            return;
        }
        krakPotMainScreen->animationStep_ae1_++;
        return;
    }
    if (flags & 0x100) {
        if (!krakPotMainScreen->potObject_2e4_.HasAnimationReachedEnd())
            return;
        if (krakPotMainScreen->animationStep_ae1_ == 0) {
            krakPotMainScreen->effectObject_43c_.MaybeSetRegularAnimation(data_ov006_02160092, 0);
        } else if (krakPotMainScreen->animationStep_ae1_ == 1) {
            krakPotMainScreen->effectObject_43c_.MaybeSetRegularAnimation(data_ov006_02160094, 1);
        } else if (krakPotMainScreen->animationStep_ae1_ == 2) {
            krakPotMainScreen->animationStep_ae1_ = 0;
            krakPotMainScreen->potObject_2e4_.StopCurrentAnimation();
            krakPotMainScreen->potObject_2e4_.MaybeSetRegularAnimation(gAlchemyOutAnimationName_ov006_02160096, 1);
            krakPotMainScreen->effectObject_43c_.MaybeSetRegularAnimation(data_ov006_0216009e, 0);
            krakPotMainScreen->itemPositionObject_4e8_.MaybeSetRegularAnimation(gAlchemyOutAnimationName_ov006_02160096, 1);
            krakPotMainScreen->flags_ae2_ &= ~0x100;
            return;
        }
        krakPotMainScreen->animationStep_ae1_++;
        return;
    }
    if (flags & 0x200) {
        krakPotMainScreen->flags_ae2_ = flags | 0x800;
        if (!krakPotMainScreen->potObject_2e4_.HasAnimationStopped()) {
            krakPotMainScreen->animationStep_ae1_++;
            return;
        }
        ClearFlags04((GameResources*)gameResources, 0x2000);
        UnloadExtraSoundSet_0205ebec(gSoundEffectManager_02108760);
        krakPotMainScreen->animationStep_ae1_ = 0;
        krakPotMainScreen->potObject_2e4_.MaybeSetRegularAnimation(gJoyAnimationName_ov006_021600a0, 1);
        krakPotMainScreen->effectObject_43c_.StopCurrentAnimation();
        krakPotMainScreen->flags_ae2_ &= ~0x200;
        return;
    }
    if (flags & 0x400) {
        if (krakPotMainScreen->potObject_2e4_.HasAnimationStopped()) {
            krakPotMainScreen->animationStep_ae1_ = 0;
            krakPotMainScreen->potObject_2e4_.MaybeSetRegularAnimation(gStandAnimationName_ov006_021600a9, 0);
            krakPotMainScreen->effectObject_43c_.StopCurrentAnimation();
            krakPotMainScreen->flags_ae2_ &= ~0x400;
            return;
        }
        krakPotMainScreen->potObject_2e4_.MaybeSetRegularAnimation(gJoyAnimationName_ov006_021600a0, 1);
        return;
    }
    krakPotMainScreen->animationStep_ae1_ = 0;
    krakPotMainScreen->potObject_2e4_.MaybeSetRegularAnimation(gStandAnimationName_ov006_021600a9, 0);
    krakPotMainScreen->effectObject_43c_.StopCurrentAnimation();
}
