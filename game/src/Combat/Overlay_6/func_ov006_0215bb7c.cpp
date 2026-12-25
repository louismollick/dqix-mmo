#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov006_0215bb7c_2786 = 0x962 };
#else
enum { Enum_ov006_0215bb7c_2786 = 0xae2 };
#endif

struct KeyRepeat_02081f20_2;
struct SoundEffectManager_02108760;
struct MenuLayout_0207fdcc_2;
struct Struct_ov006_0215951c;
struct MenuLayout_0207fe44;
struct Struct_ov006_02158c28;
struct Struct_ov006_021596f0;

struct Struct_ov006_02154614 {
    char unknown_0_[Enum_ov006_0215bb7c_2786];
    unsigned short flags_ae2_;
};

struct Struct_ov000_0217ab8c;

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
    int unknown_100_[0x4c / 4];
    int unknown_14c_[0xc / 4];
    int stringList_158_[0x18 / 4];
    char itemNames_170_[0xc];
#if defined(jpn)
    char unknown_174_[8];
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

extern "C" void ShowMenuLayoutWindow_02080c20(MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void CloseMenuLayoutWindow_0207fdcc(MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowCursorMark_02081ea4(MenuLayout_0207fdcc_2* menuLayout, int windowId, int hasCursorMark);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void func_ov006_0215951c(Struct_ov006_0215951c* arg0);
extern "C" void ClearMenuLayoutWindowHighlights_020804fc(void* menuLayout, int windowId);
extern "C" void DrawIngredientListPage_ov006_0215f4dc(KrakPotMenu_ov006_02157a60* menu);
extern "C" void ShowIngredientListLayoutGroup_ov006_021573c8(void* layout);
extern "C" void func_ov006_021553bc(Struct_ov006_02154614* arg0, short* arg1, unsigned char* arg2);
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2* keyRepeat);
extern "C" void func_ov006_02155710(Struct_ov006_02154614* arg0, short arg1, unsigned char arg2);
extern "C" int UpdateKrakPotIngredientListButtons_ov006_021595b4(KrakPotMenu_ov006_02157a60* menu);
extern "C" unsigned char IsKrakPotConfirmPressed_ov006_02158a28(KrakPotMenu_ov006_02157a60* menu);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int, int);
extern "C" int func_ov006_02159218(KrakPotMenu_ov006_02157a60* arg0);
extern "C" unsigned char IsKrakPotCancelPressed_ov006_02158b78(KrakPotMenu_ov006_02157a60* menu);
extern "C" void CloseMenuLayoutWindows_0207fe44(MenuLayout_0207fe44* menuLayout);
extern "C" void CloseKrakPotOnYPress_ov006_02158c28(Struct_ov006_02158c28* menu);
extern "C" void func_ov006_0215943c(KrakPotMenu_ov006_02157a60* arg0);
extern "C" int func_ov006_02159564(void* arg0);
extern "C" void GetKrakPotCursorIngredient_ov006_02159274(KrakPotMenu_ov006_02157a60* menu, unsigned char* outCategory, short* outItemId, unsigned char* outHeldCount);
extern "C" void func_ov006_021596f0(Struct_ov006_021596f0* arg0);
extern "C" int func_ov006_02159834(KrakPotMenu_ov006_02157a60* arg0);
extern "C" void func_ov006_02159108(KrakPotMenu_ov006_02157a60* arg0, unsigned char arg1, short arg2, unsigned char arg3);

extern "C" char gSoundEffectManager_02108760[];

static inline unsigned char inline_ov006_0215bb7c(KrakPotMenu_ov006_02157a60* arg0) { return arg0->ingredientCategory_38a_; }

static inline unsigned char inline_ov003_0216e714(KrakPotMenu_ov006_02157a60* arg0) { return arg0->quantity_38b_; }

// USA: UpdateKrakPotFirstIngredientChoice_ov006_0215bb7c
extern "C" ARM void UpdateKrakPotFirstIngredientChoice_ov006_0215bb7c(KrakPotMenu_ov006_02157a60* menu) {
    Struct_ov000_0217ab8c* menuLayout = menu->unknown_14_;
    if (menu->step_390_ == 0)
    {
        ShowMenuLayoutWindow_02080c20((MenuLayout_0207fdcc_2*)menuLayout, 0x10);
        ShowMenuLayoutWindow_02080c20((MenuLayout_0207fdcc_2*)menuLayout, 0x11);
        SetMenuLayoutWindowPalette_02080c68(menuLayout, 0x11, 1);
        menu->unknown_10_->flags_ae2_ &= ~0x10;
        CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menuLayout, 0);
        CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menuLayout, 1);
        menu->activeWindowId_36e_ = 0x10;
        if (menu->categoryTextId_362_ < 0)
            menu->categoryTextId_362_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, menu->activeWindowId_36e_);
        SetMenuLayoutWindowCursorMark_02081ea4((MenuLayout_0207fdcc_2*)menuLayout, menu->activeWindowId_36e_, 0);
        OpenMenuLayoutWindow_020813ec(menuLayout, menu->activeWindowId_36e_);
        SetMenuLayoutWindowPalette_02080c68(menuLayout, menu->activeWindowId_36e_, 0);
        unsigned char i;
        menu->unknown_370_ = -1;
        menu->quantity_38b_ = 0;
        for (i = 0; i < 3; i++)
        {
            menu->ingredientIds_378_[i] = -1;
            menu->unknown_38c_[i] = 0;
        }
        func_ov006_0215951c((Struct_ov006_0215951c*)menu);
        SetMenuLayoutWindowCursorMark_02081ea4((MenuLayout_0207fdcc_2*)menuLayout, 0x11, 0);
        ClearMenuLayoutWindowHighlights_020804fc(menuLayout, 0x11);
        DrawIngredientListPage_ov006_0215f4dc(menu);
        menu->unknown_394_ |= 0x10;
        ShowIngredientListLayoutGroup_ov006_021573c8(menu->unknown_100_);
        func_ov006_021553bc(menu->unknown_10_, menu->ingredientIds_378_, menu->unknown_38c_);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
        menu->pCursorTextId_44_ = 0;
        func_ov006_02155710(menu->unknown_10_, -1, 0);
        menu->step_390_++;
    }
    else if (menu->step_390_ == 1)
    {
        if (UpdateKrakPotIngredientListButtons_ov006_021595b4(menu))
            return;
        menu->pCursorTextId_44_ = &menu->categoryTextId_362_;
        if (menu->previousCursorTextId_35e_ != *menu->pCursorTextId_44_)
        {
            func_ov006_0215951c((Struct_ov006_0215951c*)menu);
            DrawIngredientListPage_ov006_0215f4dc(menu);
        }
        if (IsKrakPotConfirmPressed_ov006_02158a28(menu))
        {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            if (!func_ov006_02159218(menu))
                return;
            SetMenuLayoutWindowPalette_02080c68(menuLayout, menu->activeWindowId_36e_, 1);
            SetMenuLayoutWindowCursorMark_02081ea4((MenuLayout_0207fdcc_2*)menuLayout, menu->activeWindowId_36e_, 1);
            SetMenuLayoutWindowPalette_02080c68(menuLayout, 0x11, 0);
            menu->step_390_++;
        }
        else if (IsKrakPotCancelPressed_ov006_02158b78(menu))
        {
            menu->isItemInfoPanelHideRequested_432_ = 1;
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            menu->unknown_364_ = -1;
            menu->state_38f_ = 4;
            menu->step_390_ = 0;
            menu->unknown_394_ &= ~0x10;
            menu->unknown_394_ |= 0x20;
            menu->messageId_37e_ = 0;
            menu->messageStep_392_ = 0;
        }
        CloseKrakPotOnYPress_ov006_02158c28((Struct_ov006_02158c28*)menu);
    }
    else if (menu->step_390_ == 2)
    {
        unsigned char i;
        for (i = 0; i < 3; i++)
        {
            menu->ingredientIds_378_[i] = -1;
            menu->unknown_38c_[i] = 0;
        }
        func_ov006_0215943c(menu);
        func_ov006_021553bc(menu->unknown_10_, menu->ingredientIds_378_, menu->unknown_38c_);
        menu->step_390_++;
    }
    else if (menu->step_390_ == 3)
    {
        if (func_ov006_02159564(menu))
            return;
        if (IsKrakPotConfirmPressed_ov006_02158a28(menu) && menu->previousCursorTextId_35e_ == *menu->pCursorTextId_44_)
        {
            unsigned char category = 0;
            unsigned char heldCount = 0;
            short itemId = 0;
            GetKrakPotCursorIngredient_ov006_02159274(menu, &category, &itemId, &heldCount);
            if (heldCount)
            {
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
                ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
                menu->pCursorTextId_44_ = 0;
                SetMenuLayoutWindowCursorMark_02081ea4((MenuLayout_0207fdcc_2*)menu->unknown_14_, 0x11, 1);
                menu->ingredientCategory_38a_ = category;
                menu->unknown_370_ = itemId;
                menu->quantity_38b_ = 1;
                menu->step_390_++;
                menu->unknown_394_ &= ~0x10;
                menu->unknown_394_ |= 0x20;
                menu->messageId_37e_ = 9;
                menu->messageStep_392_ = 0;
                return;
            }
        }
        else if (IsKrakPotCancelPressed_ov006_02158b78(menu))
        {
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            menu->unknown_364_ = -1;
            menu->step_390_ = 0;
        }
        CloseKrakPotOnYPress_ov006_02158c28((Struct_ov006_02158c28*)menu);
    }
    else if (menu->step_390_ == 4)
    {
        func_ov006_021596f0((Struct_ov006_021596f0*)menu);
        menu->touchRepeatTimer_393_ = 0;
        menu->step_390_++;
    }
    else if (menu->step_390_ == 5)
    {
        menu->blinkTimer_42c_ = 0;
        int quantityInput = func_ov006_02159834(menu);
        if (quantityInput == 1)
            return;
        if (g_keyManager.TestKeysPressed(1) || quantityInput == 2)
        {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            menu->unknown_394_ &= ~8;
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menuLayout, 6);
            unsigned char ingredientCategory = inline_ov006_0215bb7c(menu);
            unsigned char quantity = inline_ov003_0216e714(menu);
            func_ov006_02159108(menu, ingredientCategory, menu->unknown_370_, quantity);
            func_ov006_021553bc(menu->unknown_10_, menu->ingredientIds_378_, menu->unknown_38c_);
            menu->state_38f_ = 6;
            menu->step_390_ = 0;
#if !defined(jpn)
            menu->batchCount_387_ = menu->quantity_38b_;
#endif
            menu->messageId_37e_ = 0x39;
            menu->messageStep_392_ = 0;
            menu->unknown_394_ |= 0x20 | 0x100;
        }
        else if (IsKrakPotCancelPressed_ov006_02158b78(menu) || quantityInput == 3)
        {
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            menu->unknown_394_ &= ~8;
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menuLayout, 6);
            menu->step_390_ = 0;
            menu->messageId_37e_ = 0x24;
            menu->messageStep_392_ = 0;
            menu->unknown_394_ |= 0x20 | 0x100;
        }
    }
}
