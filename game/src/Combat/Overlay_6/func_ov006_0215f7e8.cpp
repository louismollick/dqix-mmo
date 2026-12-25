#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_ov006_02154614;
struct Struct_ov006_02158d50_2;
struct MenuLayout_02080fa8;
struct Struct_0201099c_3;
struct MenuLayout_02080f8c;
struct MenuLayout_02080cc0;
struct MenuLayout_0207fdcc_2;

struct Struct_ov006_021537d0 {
    short recipeId_0_;
    short resultItemId_2_;
    char unknown_4_[0x18];
    Struct_ov006_021537d0* pNext_1c_;
};

struct Struct_ov006_021555b0 {
    short unknown_0_;
    unsigned short isMade_2_0_ : 1;
    unsigned short isKnown_2_1_ : 1;
    unsigned short unknown_2_2_ : 14;
};

struct KrakPotMenu_ov006_02157a60 {
#if !defined(jpn)
    int unknown_0_;
    char** pRowNames_4_;
#endif
    void* unknown_8_;
    void* pAllocators_c_;
    Struct_ov006_02154614* unknown_10_;
    void* unknown_14_;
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
#if defined(jpn)
    int unknown_f8_[0x48 / 4];
#else
    int unknown_100_[0x4c / 4];
#endif
    int unknown_14c_[0xc / 4];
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

extern "C" Struct_ov006_021537d0* func_ov006_02158d50(Struct_ov006_02158d50_2* arg0, short arg1);
extern "C" void ShowMenuLayoutWindowTexts_02080bac(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowTextsSelectable_0208065c(void* layout, int windowId);
extern "C" void SetMenuLayoutTextValue_02080fa8(MenuLayout_02080fa8* menuLayout, int textId, int value);
extern "C" void SetMenuLayoutTextString_02080f8c(MenuLayout_02080f8c* menuLayout, int textId, int text);
extern "C" void SetMenuLayoutTextColor_02080cc0(MenuLayout_02080cc0* menuLayout, int textId, int color);
extern "C" Struct_ov006_021555b0* func_ov006_02153c6c(void* arg0, short arg1);
extern "C" const char** FindNounInTable_020e5294(void* nounTable, int nounId);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" void ExpandInflectionTags_020e4864(const char* text, char* buffer, int, int, int, int);
extern "C" void CapitalizeMenuLayoutText_020805f4(void* menuLayout, int textId);
extern "C" void SetMenuLayoutTextUnselectable_020806b0(void* layout, int textId);
extern "C" void HideMenuLayoutText_02080b2c(void* menuLayout, int textId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void SetMenuLayoutWindowCursorMark_02081ea4(MenuLayout_0207fdcc_2* menuLayout, int windowId, int hasCursorMark);
extern "C" void SetMenuLayoutWindowPageArrows_02081130(void* menuLayout, int windowId, int hasPageArrows);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);

// USA: DrawRecipeListPage_ov006_0215f7e8
extern "C" ARM void DrawRecipeListPage_ov006_0215f7e8(KrakPotMenu_ov006_02157a60* menu) {
    Struct_ov006_021537d0* pageFirstRecipe = func_ov006_02158d50((Struct_ov006_02158d50_2*)menu, menu->page_388_);
    menu->pPageFirstRecipe_30_ = pageFirstRecipe;
    if (pageFirstRecipe == 0)
        return;
    menu->unknown_394_ &= ~4;
    if (menu->pageCount_389_ > 1)
        menu->unknown_394_ |= 4;
    void* menuLayout = menu->unknown_14_;
    ShowMenuLayoutWindowTexts_02080bac(menuLayout, 9);
    SetMenuLayoutWindowTextsSelectable_0208065c(menuLayout, 9);
    SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)menuLayout, 0x3a, menu->page_388_ + 1);
    SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)menuLayout, 0x3b, menu->pageCount_389_);
    Struct_ov006_021537d0* recipe = menu->pPageFirstRecipe_30_;
    const char* unknownRecipeText = ((StringList*)((Struct_0201099c_3*)menu->stringList_158_))->GetString(0x25);
    short nameTextId = 0x29;
    for (unsigned char i = 0; i < 0x10; i++)
    {
        if (recipe != 0)
        {
            SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menuLayout, nameTextId, (int)unknownRecipeText);
            SetMenuLayoutTextColor_02080cc0((MenuLayout_02080cc0*)menuLayout, nameTextId, 3);
            Struct_ov006_021555b0* recipeState = func_ov006_02153c6c(menu->unknown_74_, recipe->recipeId_0_);
            if (recipeState != 0)
            {
                const char* name = unknownRecipeText;
#if defined(jpn)
                if (recipeState->isKnown_2_1_)
                    name = ((StringList*)((Struct_0201099c_3*)menu->itemNames_170_))->GetString(recipe->resultItemId_2_);
                SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menuLayout, nameTextId, (int)name);
#else
                if (recipeState->isKnown_2_1_)
                {
                    const char** noun = FindNounInTable_020e5294(menu->itemNames_170_, recipe->resultItemId_2_);
                    if (noun != 0)
                    {
                        memset(menu->pRowNames_4_[i], 0, 4);
                        ExpandInflectionTags_020e4864(*noun, menu->pRowNames_4_[i], 1, 0, 0, 0);
                        name = menu->pRowNames_4_[i];
                    }
                }
                SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menuLayout, nameTextId, (int)name);
                CapitalizeMenuLayoutText_020805f4(menuLayout, nameTextId);
#endif
                SetMenuLayoutTextColor_02080cc0((MenuLayout_02080cc0*)menuLayout, nameTextId, 0xf);
            }
            recipe = recipe->pNext_1c_;
        }
        else
        {
            SetMenuLayoutTextUnselectable_020806b0(menuLayout, nameTextId);
            HideMenuLayoutText_02080b2c(menuLayout, nameTextId);
        }
        nameTextId++;
    }
    SetMenuLayoutWindowPalette_02080c68(menuLayout, 9, 0);
    SetMenuLayoutWindowCursorMark_02081ea4((MenuLayout_0207fdcc_2*)menuLayout, 9, 0);
    SetMenuLayoutWindowPageArrows_02081130(menuLayout, 9, (menu->unknown_394_ & 4) ? 1 : 0);
    OpenMenuLayoutWindow_020813ec(menuLayout, 9);
}
