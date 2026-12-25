#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov006_0215b7e8_54 = 0x2a, Enum_ov006_0215b7e8_76 = 0x48, Enum_ov006_0215b7e8_4180 = 0x1054 };
#else
enum { Enum_ov006_0215b7e8_54 = 0x36, Enum_ov006_0215b7e8_76 = 0x4c, Enum_ov006_0215b7e8_4696 = 0x1258 };
#endif

struct KeyRepeat_02081f20_2;
struct SoundEffectManager_02108760;
struct MenuLayout_0207fdcc_2;
struct Struct_ov006_0215b7e8_2;
struct MenuLayout_0207fe44;
struct Struct_ov006_02154614;

struct Struct_ov006_0215b7e8 {
    char unknown_0_[0x16];
    unsigned char flags_16_;
};

struct Struct_ov000_0217ab8c {
    char unknown_0_[Enum_ov006_0215b7e8_54];
    short cursorTextId_36_;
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
    void* pFirstRecipe_2c_;
    void* pPageFirstRecipe_30_;
    void* pRecipe_34_;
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
    int unknown_100_[Enum_ov006_0215b7e8_76 / 4];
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

extern "C" void SetKrakPotRecipeShown_ov006_021570fc(Struct_ov006_02154614* krakPotMainScreen, int isRecipeShown);
extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void ShowKrakPotMainMenuDescription_ov006_0215f348(Struct_ov006_0215b7e8_2* menu);
extern "C" void SetMenuLayoutWindowCursorMark_02081ea4(MenuLayout_0207fdcc_2* menuLayout, int windowId, int hasCursorMark);
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2* keyRepeat);
extern "C" void HideMenuLayoutWindow_02080c04(MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void ShowMenuLayoutWindow_02080c20(MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" unsigned char IsKrakPotConfirmPressed_ov006_02158a28(KrakPotMenu_ov006_02157a60* menu);
extern "C" unsigned char IsKrakPotCancelPressed_ov006_02158b78(KrakPotMenu_ov006_02157a60* menu);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int, int);
extern "C" void CloseMenuLayoutWindows_0207fe44(MenuLayout_0207fe44* menuLayout);
extern "C" Struct_ov006_0215b7e8* FindLayoutGroup_ov006_02157368(void* layout, short id);
extern "C" void BuildKrakPotItemLists_ov006_02158de0(KrakPotMenu_ov006_02157a60* menu);
extern "C" void CloseMenuLayoutWindow_0207fdcc(MenuLayout_0207fdcc_2* menuLayout, int windowId);

extern "C" char gSoundEffectManager_02108760[];

// USA: UpdateKrakPotMainMenu_ov006_0215b7e8
extern "C" ARM void UpdateKrakPotMainMenu_ov006_0215b7e8(KrakPotMenu_ov006_02157a60* menu) {
    Struct_ov000_0217ab8c* menuLayout = menu->unknown_14_;
    if (menu->step_390_ == 0)
    {
        SetKrakPotRecipeShown_ov006_021570fc(menu->unknown_10_, 1);
        menu->bgSpriteIndex_397_ = 0;
        menu->activeWindowId_36e_ = 2;
        if (menu->mainMenuTextId_360_ < 0)
            menu->mainMenuTextId_360_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, menu->activeWindowId_36e_);
        menuLayout->cursorTextId_36_ = menu->mainMenuTextId_360_;
        OpenMenuLayoutWindow_020813ec(menuLayout, menu->activeWindowId_36e_);
        ShowKrakPotMainMenuDescription_ov006_0215f348((Struct_ov006_0215b7e8_2*)menu);
        SetMenuLayoutWindowCursorMark_02081ea4((MenuLayout_0207fdcc_2*)menuLayout, menu->activeWindowId_36e_, 0);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
        menu->pCursorTextId_44_ = 0;
        menu->step_390_++;
        if (menu->mainMenuTextId_360_ == 4)
            HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menuLayout, 3);
        else
            ShowMenuLayoutWindow_02080c20((MenuLayout_0207fdcc_2*)menuLayout, 3);
    }
    else if (menu->step_390_ == 1)
    {
        menu->pCursorTextId_44_ = &menu->mainMenuTextId_360_;
        if (menu->previousCursorTextId_35e_ != *menu->pCursorTextId_44_)
        {
            if (menu->mainMenuTextId_360_ == 4)
                HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menuLayout, 3);
            else
                ShowMenuLayoutWindow_02080c20((MenuLayout_0207fdcc_2*)menuLayout, 3);
            ShowKrakPotMainMenuDescription_ov006_0215f348((Struct_ov006_0215b7e8_2*)menu);
        }
        menu->blinkTimer_42c_ = 0;
        if (IsKrakPotConfirmPressed_ov006_02158a28(menu))
        {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            switch (menu->mainMenuTextId_360_)
            {
            case 2:
                menu->unknown_366_ = -1;
                CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                menu->state_38f_ = 9;
                menu->step_390_ = 0;
                {
                    Struct_ov006_0215b7e8* ingredientQuantityGroup = FindLayoutGroup_ov006_02157368(menu->unknown_100_, 0x50);
                    if (ingredientQuantityGroup != 0)
                        ingredientQuantityGroup->flags_16_ &= ~1;
                }
                {
                    Struct_ov006_0215b7e8* recipeQuantityGroup = FindLayoutGroup_ov006_02157368(menu->unknown_100_, 0x4f);
                    if (recipeQuantityGroup != 0)
                        recipeQuantityGroup->flags_16_ |= 1;
                }
                {
                    Struct_ov006_0215b7e8* var3 = FindLayoutGroup_ov006_02157368(menu->unknown_100_, 0xe);
                    if (var3 != 0)
                        var3->flags_16_ &= ~1;
                }
                {
                    Struct_ov006_0215b7e8* recipeListGroup = FindLayoutGroup_ov006_02157368(menu->unknown_100_, 0xf);
                    if (recipeListGroup != 0)
                        recipeListGroup->flags_16_ |= 1;
                }
                {
                    Struct_ov006_0215b7e8* ingredientListGroup = FindLayoutGroup_ov006_02157368(menu->unknown_100_, 0x15);
                    if (ingredientListGroup != 0)
                        ingredientListGroup->flags_16_ &= ~1;
                }
                break;
            case 3:
            {
                BuildKrakPotItemLists_ov006_02158de0(menu);
                unsigned short* entryCounts = menu->pEntryCounts_50_;
                unsigned char i;
                int hasIngredients = 0;
                if (entryCounts != 0)
                {
                    for (i = 0; i < 9; i++)
                    {
                        if (entryCounts[i] != 0)
                        {
                            hasIngredients = 1;
                            break;
                        }
                    }
                    if (entryCounts[8] != 0)
                        hasIngredients = 1;
                }
                if (hasIngredients)
                {
                    menu->categoryTextId_362_ = -1;
                    menu->unknown_364_ = -1;
                    CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                    menu->state_38f_ = 5;
                    menu->step_390_ = 0;
                    SetKrakPotRecipeShown_ov006_021570fc(menu->unknown_10_, 1);
                    menu->messageId_37e_ = 0x24;
                    menu->messageStep_392_ = 0;
                    menu->unknown_394_ |= 0x20 | 0x100;
                    break;
                }
                menu->unknown_394_ |= 0x20;
                menu->messageId_37e_ = 0x35;
                menu->messageStep_392_ = 0;
                SetMenuLayoutWindowCursorMark_02081ea4((MenuLayout_0207fdcc_2*)menuLayout, menu->activeWindowId_36e_, 1);
                menu->step_390_ = 0;
                ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
                menu->pCursorTextId_44_ = 0;
                return;
            }
            case 4:
                menu->state_38f_ = 0xc;
                menu->step_390_ = 0;
                break;
            }
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menuLayout, 3);
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menuLayout, menu->activeWindowId_36e_);
            return;
        }
        if (IsKrakPotCancelPressed_ov006_02158b78(menu) || g_keyManager.TestKeysPressed(0x800))
        {
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
            menu->state_38f_ = 0xc;
            menu->step_390_ = 0;
        }
    }
}
