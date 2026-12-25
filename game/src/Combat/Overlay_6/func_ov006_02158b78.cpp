#if defined(jpn)
#define R(j,u) (j)
#define func_ov006_0215f3d8 func_ov006_021607f8
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Input/Input.h"

struct YesNoWindow_020e28dc;
struct MenuLayout_0207fdcc_2;

struct Struct_ov006_021580b8 {
    char unknown_0_[0x28];
};

struct Struct_ov006_02156e54_2 {
    int unknown_0_[0x70 / 4];
};

struct Struct_ov006_02154614;

extern "C" int IsYesNoWindowOpen_020e28dc(YesNoWindow_020e28dc*);
extern "C" int IsYesNoWindowCancelPressed_020e2984(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" int IsPointInMenuLayoutWindow_02080d54(MenuLayout_0207fdcc_2*, int, int, int);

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
    Struct_ov006_021580b8* pMetatiles_24_;
    void* pSpriteList_28_;
    void* pFirstRecipe_2c_;
    void* pPageFirstRecipe_30_;
    void* pRecipe_34_;
    void* unknown_38_;
    char unknown_3c_[8];
    short* pCursorTextId_44_;
    short** unknown_48_;
    unsigned char** unknown1_4c_;
    unsigned short* pEntryCounts_50_;
#if defined(jpn)
    char unknown_4c_[8];
#endif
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
    Struct_ov006_02156e54_2 unknown_3b8_;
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

// USA: IsKrakPotCancelPressed_ov006_02158b78
extern "C" ARM unsigned char IsKrakPotCancelPressed_ov006_02158b78(KrakPotMenu_ov006_02157a60* menu)
{
    unsigned char isCancelled = 0;
    if (g_keyManager.TestKeysPressed(2))
        isCancelled = 1;
    if (menu->unknown_18_ != 0 && IsYesNoWindowOpen_020e28dc((YesNoWindow_020e28dc*)menu->unknown_18_))
    {
        if (IsYesNoWindowCancelPressed_020e2984((struct YesNoWindow_020e28dc*)menu->unknown_18_))
            isCancelled = 1;
    }
    else if (g_touchInput.pressed_)
    {
        int touchX;
        int touchY;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        if (!IsPointInMenuLayoutWindow_02080d54((MenuLayout_0207fdcc_2*)menu->unknown_14_, menu->activeWindowId_36e_, (short)touchX, (short)touchY))
            isCancelled = 1;
    }
    return isCancelled;
}
