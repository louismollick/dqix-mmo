#if defined(jpn)
#define R(j,u) (j)
#define data_ov006_0215ffb4 data_ov006_02161318
#define data_ov006_0215ffc0 data_ov006_0216131b
#define data_ov006_0215ffc4 data_ov006_02161328
#define data_ov006_0215ffca data_ov006_02161336
#define data_ov006_0215ffe2 data_ov006_0216132e
#define data_ov006_0215fff4 data_ov006_02161346
#define func_ov006_021547c8 func_ov006_02155f30
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

struct Struct_ov006_021580b8 {
    char unknown_0_[0x14];
    int positionX_14_;
    int positionY_18_;
    char unknown_1c_[6];
    unsigned char unknown_22_;
    char unknown_23_[2];
    unsigned char unknown_25_;
    unsigned char unknown_26_;
    char unknown_27_;
};

struct Struct_ov006_02156e54_2 {
    int unknown_0_[0x70 / 4];
};

struct Struct_ov006_02154614;

extern "C" {
void* memcpy(void*, const void*, unsigned int);
extern const short data_ov006_0215fff4[];
extern const short data_ov006_0215ffe2[];
extern const unsigned char data_ov006_0215ffc0[];
}

extern "C" void GetLayoutGroupFirstElementPosition_ov023_021e2bdc(void*, int, short*, short*);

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
    int unknown_17c_[4][0x74 / 4];
#if defined(jpn)
    char unknown_344_[8];
#endif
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

// USA: func_ov006_021587d0
extern "C" ARM void func_ov006_021587d0(KrakPotMenu_ov006_02157a60* arg0)
{
    if (!(arg0->unknown_394_ & 8))
        return;
    short var0[5];
    memcpy(var0, data_ov006_0215fff4, sizeof(var0));
    if (arg0->state_38f_ == 10)
    {
        var0[0] = 0x1f;
        var0[1] = 0x20;
        var0[2] = 0x21;
        var0[3] = 0x22;
    }
    for (unsigned char var1 = 0; var0[var1] >= 0; var1++)
    {
        short var2;
        short var3;
        GetLayoutGroupFirstElementPosition_ov023_021e2bdc(arg0->unknown_100_, var0[var1], &var2, &var3);
        short var4 = data_ov006_0215ffe2[var1];
        Struct_ov006_021580b8* var5 = &arg0->pMetatiles_24_[var4];
        if (var4 == 0xb && arg0->isQuantityRaised_430_ != 0)
        {
            var2++;
            var3++;
        }
        if (var4 == 0xc && arg0->isQuantityLowered_431_ != 0)
        {
            var2++;
            var3++;
        }
        var5->positionX_14_ = var2 << 12;
        var5->positionY_18_ = var3 << 12;
        var5->unknown_22_ = data_ov006_0215ffc0[var1];
        ((OBJSpriteSet*)(arg0->spriteSet_ac_))->DrawMetatile((OBJSpriteSet::Metatile*)(var5));
    }
}
