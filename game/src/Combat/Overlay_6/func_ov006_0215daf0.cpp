#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov006_0215daf0_54 = 0x2a, Enum_ov006_0215daf0_76 = 0x48, Enum_ov006_0215daf0_4180 = 0x1054 };
#else
enum { Enum_ov006_0215daf0_54 = 0x36, Enum_ov006_0215daf0_76 = 0x4c, Enum_ov006_0215daf0_4696 = 0x1258 };
#endif

struct KeyRepeat_02081f20_2;
struct SoundEffectManager_02108760;
struct MenuLayout_0207fdcc_2;
struct MenuLayout_0207fe44;
struct Struct_02071ffc_4;
struct Struct_ov006_02157184;
struct Struct_ov006_02158c28;
struct Struct_ov006_02154614;
struct Struct_ov006_021537d0;

struct Struct_ov000_0217ab8c {
    char unknown_0_[Enum_ov006_0215daf0_54];
    short cursorTextId_36_;
};

struct Struct_ov006_0215b1a0 {
    Struct_ov006_021537d0* pFirstRecipe_0_;
    int unknown_4_[2];
};

struct KrakPotMenu_ov006_02157a60 {
#if !defined(jpn)
    int unknown_0_;
    char** pRowNames_4_;
#endif
    void* unknown_8_;
    void* pAllocators_c_;
    Struct_ov006_02154614* unknown_10_;
    Struct_ov000_0217ab8c* unknown_14_;
    void* unknown_18_;
    void* unknown_1c_;
    void* pTextWindows_20_;
    void* pMetatiles_24_;
    void* pSpriteList_28_;
    Struct_ov006_021537d0* pFirstRecipe_2c_;
    Struct_ov006_021537d0* pPageFirstRecipe_30_;
    Struct_ov006_021537d0* pRecipe_34_;
    void* unknown_38_;
    char unknown_3c_[8];
    short* pCursorTextId_44_;
    short** unknown_48_;
    unsigned char** unknown_4c_;
    unsigned short* pEntryCounts_50_;
    int unknown_54_[0x20 / 4];
    int unknown_74_[0x28 / 4];
    int unknown_9c_[0xc / 4];
    unsigned short repeatedKey_a8_;
    unsigned char unknown_aa_;
    int spriteSet_ac_[0x54 / 4];
    int unknown_100_[Enum_ov006_0215daf0_76 / 4];
    Struct_ov006_0215b1a0 unknown_14c_;
    int stringList_158_[0x18 / 4];
    char itemNames_170_[0xc];
#if defined(jpn)
    char unknown1_170_[0xc];
#endif
    int unknown_17c_[4][0x74 / 4];
    int unknown_34c_;
    int cursorFlags_350_;
    int loadTaskId_354_;
    int unknown_358_;
    short recipeCount_35c_;
    short previousCursorTextId_35e_;
    short mainMenuTextId_360_;
    short categoryTextId_362_;
    short unknown_364_;
    short unknown_366_;
    short subcategoryTextId_368_;
    short recipeTextId_36a_;
    short yesNoTextId_36c_;
    short activeWindowId_36e_;
    short unknown_370_;
    unsigned short unknown_372_[3];
    short ingredientIds_378_[3];
    short messageId_37e_;
    unsigned short unknown_380_;
    short recipeChance_382_;
    signed char categoryFilter_384_;
    signed char subcategoryFilter_385_;
    unsigned char sortOrder_386_;
    unsigned char batchCount_387_;
    unsigned char page_388_;
    unsigned char pageCount_389_;
    unsigned char ingredientCategory_38a_;
    unsigned char quantity_38b_;
    unsigned char unknown_38c_[3];
    unsigned char state_38f_;
    unsigned char step_390_;
    unsigned char unknown_391_;
    unsigned char messageStep_392_;
    unsigned char touchRepeatTimer_393_;
    unsigned short unknown_394_;
    unsigned char protagonistGender_396_;
    unsigned char bgSpriteIndex_397_;
    unsigned char ingredientHeldCounts_398_[3];
    int textSoundType_39c_;
    int unknown_3a0_;
    int hasTextSound_3a4_;
    unsigned int textSoundTimer_3a8_;
    int isTextSoundPlayed_3ac_;
    int messageTextSoundMode_3b0_;
    int isResultShown_3b4_;
    int unknown_3b8_[0x70 / 4];
    int spriteLoadTaskId_428_;
    signed char blinkTimer_42c_;
    unsigned char waitCount_42d_;
    unsigned char nextStep_42e_;
    unsigned char isJinglePlaying_42f_;
    unsigned char isQuantityRaised_430_;
    unsigned char isQuantityLowered_431_;
    unsigned char isItemInfoPanelHideRequested_432_;
    unsigned char isCloseRequested_433_;
    unsigned char hasHostDisconnected_434_;
};

extern "C" void OpenAlchenomiconTitle_ov006_0215fa1c(KrakPotMenu_ov006_02157a60* menu, int isCompletionShown);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2* keyRepeat);
extern "C" unsigned char IsKrakPotConfirmPressed_ov006_02158a28(KrakPotMenu_ov006_02157a60* menu);
extern "C" unsigned char IsKrakPotCancelPressed_ov006_02158b78(KrakPotMenu_ov006_02157a60* menu);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int, int);
extern "C" void FilterAndSortAlchemyRecipeList_02071ffc(Struct_02071ffc_4* recipeList, int categoryFilter, int subcategoryFilter, int sortOrder, short pageSize, short* recipeCount);
extern "C" void ResetRecipeListPages_ov006_02158cac(void* menu);
extern "C" void CloseMenuLayoutWindow_0207fdcc(MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void CloseMenuLayoutWindows_0207fe44(MenuLayout_0207fe44* menuLayout);
extern "C" void func_ov006_02157184(Struct_ov006_02157184* arg0);
extern "C" void func_ov006_0215745c(short arg0, signed char* arg1, signed char* arg2);
extern "C" void CloseKrakPotOnYPress_ov006_02158c28(Struct_ov006_02158c28* menu);

extern "C" char gSoundEffectManager_02108760[];

// USA: UpdateKrakPotRecipeCategoryChoice_ov006_0215daf0
extern "C" ARM void UpdateKrakPotRecipeCategoryChoice_ov006_0215daf0(KrakPotMenu_ov006_02157a60* menu) {
    if (menu->step_390_ == 0)
    {
        menu->bgSpriteIndex_397_ = 2;
        OpenAlchenomiconTitle_ov006_0215fa1c(menu, 1);
        menu->activeWindowId_36e_ = 8;
        if (menu->unknown_366_ < 0)
            menu->unknown_366_ = 0x24;
        menu->unknown_14_->cursorTextId_36_ = menu->unknown_366_;
        OpenMenuLayoutWindow_020813ec(menu->unknown_14_, menu->activeWindowId_36e_);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
        menu->pCursorTextId_44_ = 0;
        menu->step_390_++;
    }
    else if (menu->step_390_ == 1)
    {
        menu->pCursorTextId_44_ = &menu->unknown_366_;
        if (IsKrakPotConfirmPressed_ov006_02158a28(menu))
        {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            int isRecipeListNext = 0;
            menu->pCursorTextId_44_ = 0;
            menu->subcategoryTextId_368_ = -1;
            menu->recipeTextId_36a_ = -1;
            menu->categoryFilter_384_ = -1;
            menu->subcategoryFilter_385_ = -1;
            switch (menu->unknown_366_)
            {
            case 0x24:
                isRecipeListNext = 1;
                break;
            case 0x25:
                menu->categoryFilter_384_ = 0;
                menu->step_390_++;
                break;
            case 0x26:
                menu->step_390_++;
                break;
            case 0x27:
                menu->categoryFilter_384_ = 7;
                isRecipeListNext = 1;
                break;
            case 0x28:
                menu->categoryFilter_384_ = 8;
                isRecipeListNext = 1;
                break;
            }
            if (isRecipeListNext)
            {
                menu->state_38f_ = 0xa;
                menu->step_390_ = 0;
                menu->unknown_394_ |= 0x80;
            }
            short recipeCount = 0;
            FilterAndSortAlchemyRecipeList_02071ffc((Struct_02071ffc_4*)&menu->unknown_14c_, menu->categoryFilter_384_, menu->subcategoryFilter_385_, menu->sortOrder_386_, 0x10, &recipeCount);
            Struct_ov006_021537d0* firstRecipe = menu->unknown_14c_.pFirstRecipe_0_;
            menu->pFirstRecipe_2c_ = firstRecipe;
            menu->pPageFirstRecipe_30_ = firstRecipe;
            ResetRecipeListPages_ov006_02158cac(menu);
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->unknown_14_, menu->activeWindowId_36e_);
            return;
        }
        if (IsKrakPotCancelPressed_ov006_02158b78(menu))
        {
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menu->unknown_14_);
            menu->state_38f_ = 4;
            menu->step_390_ = 0;
            menu->bgSpriteIndex_397_ = 0;
            menu->unknown_394_ |= 0x20;
            menu->messageId_37e_ = 0;
            menu->messageStep_392_ = 0;
            func_ov006_02157184((Struct_ov006_02157184*)menu->unknown_10_);
        }
        CloseKrakPotOnYPress_ov006_02158c28((Struct_ov006_02158c28*)menu);
    }
    else if (menu->step_390_ == 2)
    {
        menu->bgSpriteIndex_397_ = 2;
        OpenAlchenomiconTitle_ov006_0215fa1c(menu, 0);
        short recipeCategoryTextId = menu->unknown_366_;
        if (recipeCategoryTextId == 0x25)
        {
            menu->activeWindowId_36e_ = 0xc;
            if (menu->subcategoryTextId_368_ < 0)
                menu->subcategoryTextId_368_ = 0x48;
        }
        else if (recipeCategoryTextId == 0x26)
        {
            menu->activeWindowId_36e_ = 0xb;
            if (menu->subcategoryTextId_368_ < 0)
                menu->subcategoryTextId_368_ = 0x40;
        }
        menu->unknown_14_->cursorTextId_36_ = menu->subcategoryTextId_368_;
        OpenMenuLayoutWindow_020813ec(menu->unknown_14_, menu->activeWindowId_36e_);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
        menu->pCursorTextId_44_ = 0;
        menu->step_390_++;
    }
    else if (menu->step_390_ == 3)
    {
        menu->pCursorTextId_44_ = &menu->subcategoryTextId_368_;
        if (IsKrakPotConfirmPressed_ov006_02158a28(menu))
        {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            menu->recipeTextId_36a_ = -1;
            func_ov006_0215745c(menu->subcategoryTextId_368_, &menu->categoryFilter_384_, &menu->subcategoryFilter_385_);
            short subcategoryRecipeCount = 0;
            FilterAndSortAlchemyRecipeList_02071ffc((Struct_02071ffc_4*)&menu->unknown_14c_, menu->categoryFilter_384_, menu->subcategoryFilter_385_, menu->sortOrder_386_, 0x10, &subcategoryRecipeCount);
            Struct_ov006_021537d0* subcategoryFirstRecipe = menu->unknown_14c_.pFirstRecipe_0_;
            menu->pFirstRecipe_2c_ = subcategoryFirstRecipe;
            menu->pPageFirstRecipe_30_ = subcategoryFirstRecipe;
            ResetRecipeListPages_ov006_02158cac(menu);
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->unknown_14_, menu->activeWindowId_36e_);
            menu->state_38f_ = 0xa;
            menu->step_390_ = 0;
            menu->unknown_394_ |= 0x80;
            return;
        }
        if (IsKrakPotCancelPressed_ov006_02158b78(menu))
        {
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            menu->subcategoryTextId_368_ = -1;
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->unknown_14_, menu->activeWindowId_36e_);
            menu->step_390_ = 0;
        }
        CloseKrakPotOnYPress_ov006_02158c28((Struct_ov006_02158c28*)menu);
    }
}
