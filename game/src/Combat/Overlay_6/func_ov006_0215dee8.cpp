#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov006_0215dee8_54 = 0x2a, Enum_ov006_0215dee8_76 = 0x48, Enum_ov006_0215dee8_4696 = 0x1054 };
#else
enum { Enum_ov006_0215dee8_54 = 0x36, Enum_ov006_0215dee8_76 = 0x4c, Enum_ov006_0215dee8_4696 = 0x1258 };
#endif

struct KeyRepeat_02081f20_2;
struct SoundEffectManager_02108760;
struct MenuLayout_0207fdcc_2;
struct Struct_ov006_02157184;
struct Struct_ov006_02158c28;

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

struct Struct_ov006_02154614 {
    char unknown_0_[Enum_ov006_0215dee8_4696];
    unsigned short flags_1258_;
};

struct Struct_ov000_0217ab8c {
    char unknown_0_[Enum_ov006_0215dee8_54];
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
    int unknown_100_[Enum_ov006_0215dee8_76 / 4];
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

extern "C" void CloseMenuLayoutWindow_0207fdcc(MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void OpenAlchenomiconTitle_ov006_0215fa1c(KrakPotMenu_ov006_02157a60* menu, int isCompletionShown);
extern "C" void func_ov006_0215fb7c(KrakPotMenu_ov006_02157a60* arg0);
extern "C" void func_ov006_0215fcf0(KrakPotMenu_ov006_02157a60* arg0);
extern "C" void DrawRecipeListPage_ov006_0215f7e8(KrakPotMenu_ov006_02157a60* menu);
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2* keyRepeat);
extern "C" Struct_ov006_021537d0* func_ov006_02158d8c(void* arg0, short arg1);
extern "C" Struct_ov006_021555b0* func_ov006_02153c6c(void* arg0, short arg1);
extern "C" void func_ov006_02153b9c(void* arg0, short arg1, unsigned char* arg2);
extern "C" void func_ov006_021555b0(Struct_ov006_02154614* arg0, Struct_ov006_021537d0* arg1, Struct_ov006_021555b0* arg2, unsigned char* arg3);
extern "C" unsigned char func_ov006_02159bb0(KrakPotMenu_ov006_02157a60* arg0);
extern "C" void func_ov006_02159c64(KrakPotMenu_ov006_02157a60* arg0);
extern "C" void SetKrakPotRecipeShown_ov006_021570fc(Struct_ov006_02154614* krakPotMainScreen, int isRecipeShown);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int, int);
extern "C" unsigned char IsKrakPotConfirmPressed_ov006_02158a28(KrakPotMenu_ov006_02157a60* menu);
extern "C" unsigned char IsKrakPotCancelPressed_ov006_02158b78(KrakPotMenu_ov006_02157a60* menu);
extern "C" int func_ov006_021537d0(void* arg0, short arg1);
extern "C" void SetMenuLayoutWindowCursorMark_02081ea4(MenuLayout_0207fdcc_2* menuLayout, int windowId, int hasCursorMark);
extern "C" void func_ov006_02157184(Struct_ov006_02157184* arg0);
extern "C" void CloseKrakPotOnYPress_ov006_02158c28(Struct_ov006_02158c28* menu);
extern "C" void func_ov006_02159db0(KrakPotMenu_ov006_02157a60* arg0);
extern "C" signed char func_ov006_02159e50(KrakPotMenu_ov006_02157a60* arg0);
struct Struct_ov006_0215a33c;
extern "C" void func_ov006_0215a33c(Struct_ov006_0215a33c*, int);
extern "C" unsigned char FinishKrakPotItemDataLoad_ov006_0215a384(KrakPotMenu_ov006_02157a60* menu, int isAlchemiracle);
extern "C" void func_ov006_0215fe34(KrakPotMenu_ov006_02157a60* arg0, void* arg1);
extern "C" unsigned char func_ov006_0215fecc(KrakPotMenu_ov006_02157a60* arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int GetEquipRestrictions_020dd4c4(signed char memberIndex, void* item);
extern "C" int func_ov006_02153a78(void* arg0, int arg1);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void func_ov006_0215f9e8(KrakPotMenu_ov006_02157a60* arg0);
extern "C" unsigned char func_ov006_021599c0(KrakPotMenu_ov006_02157a60* arg0);
extern "C" void func_ov006_0215a5dc(KrakPotMenu_ov006_02157a60* arg0);
extern "C" int IsKrakPotAnyInputPressed_ov006_02158c70();

extern "C" char gSoundEffectManager_02108760[];

// USA: UpdateKrakPotRecipeChoice_ov006_0215dee8
extern "C" ARM void UpdateKrakPotRecipeChoice_ov006_0215dee8(KrakPotMenu_ov006_02157a60* menu) {
    if (menu->step_390_ == 0)
    {
        menu->bgSpriteIndex_397_ = 1;
        CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->unknown_14_, 0);
        CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->unknown_14_, 1);
        OpenAlchenomiconTitle_ov006_0215fa1c(menu, 0);
        func_ov006_0215fb7c(menu);
        func_ov006_0215fcf0(menu);
        menu->activeWindowId_36e_ = 9;
        if (menu->recipeTextId_36a_ < 0)
            menu->recipeTextId_36a_ = 0x29;
        menu->unknown_14_->cursorTextId_36_ = menu->recipeTextId_36a_;
        DrawRecipeListPage_ov006_0215f7e8(menu);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
        menu->pCursorTextId_44_ = 0;
        menu->step_390_++;
    }
    else if (menu->step_390_ == 1)
    {
        menu->pCursorTextId_44_ = &menu->recipeTextId_36a_;
        int cursorFlags = menu->cursorFlags_350_;
        int isPageChanged = 0;
        if (cursorFlags & 0x10)
        {
            isPageChanged = 1;
            menu->page_388_++;
        }
        else if (cursorFlags & 0x20)
        {
            isPageChanged = 1;
            menu->page_388_--;
        }
        if (menu->page_388_ == 0xff)
            menu->page_388_ = menu->pageCount_389_ - 1;
        if (menu->pageCount_389_ <= menu->page_388_)
            menu->page_388_ = 0;
        Struct_ov006_021537d0* recipe = func_ov006_02158d8c(menu, menu->recipeTextId_36a_ - 0x29);
        Struct_ov006_021555b0* recipeState = 0;
        if (recipe != 0)
        {
            recipeState = func_ov006_02153c6c(menu->unknown_74_, recipe->recipeId_0_);
            func_ov006_02153b9c(menu->unknown_74_, recipe->recipeId_0_, menu->ingredientHeldCounts_398_);
        }
        func_ov006_021555b0(menu->unknown_10_, recipe, recipeState, menu->ingredientHeldCounts_398_);
        if (isPageChanged)
        {
            DrawRecipeListPage_ov006_0215f7e8(menu);
            return;
        }
        unsigned char listInput = func_ov006_02159bb0(menu);
        if (listInput == 1)
        {
            func_ov006_02159c64(menu);
            return;
        }
        if (listInput == 4)
        {
            if (recipe != 0 && recipeState != 0)
            {
                Struct_ov006_02154614* krakPotMainScreen = menu->unknown_10_;
                int isRecipeShown = (krakPotMainScreen->flags_1258_ & 0x800) ? 1 : 0;
                SetKrakPotRecipeShown_ov006_021570fc(krakPotMainScreen, isRecipeShown == 0 ? 1 : 0);
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
                return;
            }
            return;
        }
        if (IsKrakPotConfirmPressed_ov006_02158a28(menu) || listInput == 2)
        {
            if (recipe != 0 && recipeState != 0)
            {
                if (!recipeState->isKnown_2_1_)
                    return;
                menu->pRecipe_34_ = recipe;
                menu->unknown_14_->cursorTextId_36_ = *menu->pCursorTextId_44_;
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
                ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
                menu->pCursorTextId_44_ = 0;
                if (func_ov006_021537d0(menu->unknown_74_, recipe->recipeId_0_))
                {
                    SetMenuLayoutWindowCursorMark_02081ea4((MenuLayout_0207fdcc_2*)menu->unknown_14_, 9, 1);
                    menu->messageId_37e_ = 3;
                    menu->messageStep_392_ = 0;
                    menu->unknown_394_ |= 0x20;
                    menu->quantity_38b_ = 1;
                    menu->batchCount_387_ = 1;
                    menu->step_390_++;
                    return;
                }
                SetMenuLayoutWindowCursorMark_02081ea4((MenuLayout_0207fdcc_2*)menu->unknown_14_, 9, 1);
                menu->messageId_37e_ = 2;
                menu->messageStep_392_ = 0;
                menu->unknown_394_ |= 0x20;
                menu->step_390_ = 0x64;
                return;
            }
        }
        else if (IsKrakPotCancelPressed_ov006_02158b78(menu) || listInput == 3)
        {
            if (listInput == 3)
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->unknown_14_, menu->activeWindowId_36e_);
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->unknown_14_, 0xe);
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->unknown_14_, 0xf);
            menu->state_38f_ = 9;
            menu->step_390_ = 0;
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            func_ov006_02157184((Struct_ov006_02157184*)menu->unknown_10_);
            menu->bgSpriteIndex_397_ = 2;
            if (menu->unknown_366_ == 0x25 || menu->unknown_366_ == 0x26)
                menu->step_390_ = 2;
            menu->unknown_394_ &= ~0x80;
        }
        CloseKrakPotOnYPress_ov006_02158c28((Struct_ov006_02158c28*)menu);
    }
    else if (menu->step_390_ == 2)
    {
        func_ov006_02159db0(menu);
        menu->step_390_++;
    }
    else if (menu->step_390_ == 3)
    {
        signed char choice = func_ov006_02159e50(menu);
        if (choice != -1)
        {
            if (choice != 1)
                return;
            func_ov006_0215a33c((Struct_ov006_0215a33c*)menu, 0);
            menu->step_390_++;
            return;
        }
        menu->step_390_ = 0;
    }
    else if (menu->step_390_ == 4)
    {
        menu->blinkTimer_42c_ = 0;
        if (menu->spriteLoadTaskId_428_ == -1)
        {
            unsigned char isItemLoaded = FinishKrakPotItemDataLoad_ov006_0215a384(menu, 0);
            if (isItemLoaded == 0)
                return;
            func_ov006_0215fe34(menu, menu->unknown_17c_);
            return;
        }
        else
        {
            unsigned char isSpriteLoaded = func_ov006_0215fecc(menu);
            if (isSpriteLoaded == 0)
                return;
            menu->isResultShown_3b4_ = 0;
            if (!(GetEquipRestrictions_020dd4c4(GetProtagonistObjectIndex_020100a8(GameState::GetInstance()), menu->unknown_17c_) & 4))
            {
                menu->step_390_ = 7;
                return;
            }
            menu->messageId_37e_ = menu->protagonistGender_396_ + 4;
            menu->messageStep_392_ = 0;
            menu->step_390_++;
        }
    }
    else if (menu->step_390_ == 5)
    {
        func_ov006_02159db0(menu);
        menu->step_390_++;
    }
    else if (menu->step_390_ == 6)
    {
        signed char restrictionChoice = func_ov006_02159e50(menu);
        if (restrictionChoice != -1)
        {
            if (restrictionChoice == 1)
                menu->step_390_++;
            return;
        }
        menu->step_390_ = 0;
    }
    else if (menu->step_390_ == 7)
    {
        if (func_ov006_02153a78(menu->unknown_74_, 2))
        {
            menu->messageId_37e_ = 6;
            menu->messageStep_392_ = 0;
            menu->step_390_++;
            return;
        }
        menu->messageId_37e_ = 8;
        menu->messageStep_392_ = 0;
        menu->state_38f_ = 0xb;
        func_ov006_02157184((Struct_ov006_02157184*)menu->unknown_10_);
        menu->step_390_ = 0;
    }
    else if (menu->step_390_ == 8)
    {
        SetMenuLayoutWindowPalette_02080c68(menu->unknown_14_, 9, 1);
        func_ov006_0215f9e8(menu);
        menu->unknown_394_ |= 8;
        menu->touchRepeatTimer_393_ = 0;
        menu->step_390_++;
    }
    else if (menu->step_390_ == 9)
    {
        menu->blinkTimer_42c_ = 0;
        unsigned char quantityInput = func_ov006_021599c0(menu);
        if (quantityInput == 1)
            return;
        if (g_keyManager.TestKeysPressed(1) || quantityInput == 2)
        {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)menu->unknown_9c_);
            menu->pCursorTextId_44_ = 0;
            menu->batchCount_387_ = menu->quantity_38b_;
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->unknown_14_, 0xa);
            menu->state_38f_ = 0xb;
            func_ov006_02157184((Struct_ov006_02157184*)menu->unknown_10_);
            menu->step_390_ = 0;
            menu->messageId_37e_ = 7;
            menu->messageStep_392_ = 0;
            menu->unknown_394_ &= ~8;
            return;
        }
        unsigned char isCancelPressed = IsKrakPotCancelPressed_ov006_02158b78(menu);
        if (isCancelPressed == 0 && quantityInput != 3)
            return;
        CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->unknown_14_, 0xa);
        menu->step_390_ = 0;
        menu->unknown_394_ &= ~8;
        menu->quantity_38b_ = 1;
        func_ov006_0215a5dc(menu);
    }
    else if (menu->step_390_ == 0x64)
    {
        int isAnyInputPressed = IsKrakPotAnyInputPressed_ov006_02158c70();
        if (isAnyInputPressed == 0)
            return;
        menu->messageId_37e_ = 1;
        menu->messageStep_392_ = 0;
        menu->unknown_394_ |= 0x20;
        menu->step_390_++;
    }
    else if (menu->step_390_ == 0x65)
    {
        int isMessageDismissed = IsKrakPotAnyInputPressed_ov006_02158c70();
        if (isMessageDismissed != 0)
        {
            isMessageDismissed = 0;
            menu->step_390_ = 0;
        }
    }
}
