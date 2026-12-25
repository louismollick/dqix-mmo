#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_0203be4c func_0203b8a4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

#if defined(jpn)
#define func_ov006_021580b8 func_ov006_02159668
#define LOW_REGION(j,u) (j)
#else
#define LOW_REGION(j,u) (u)
#endif

struct MenuLayout_0207fdcc_2;
struct Struct_ov006_02158054;
struct BGLayer_0204b010;
struct BGLayer_0204af14;
struct Struct_02000c9c_8;
struct BGLayer_0204b8d0;
struct MenuLayout_0207fcb8;
struct MenuLayout_0207fd00;
struct MenuLayout_0207fd44_2;
struct SpriteAnimationList_0205a254;
struct SpriteAnimationList_0205a330;
struct YesNoWindow_020e28dc;
struct YesNoWindow_020e2794_2;
struct Struct_02075db0;
struct Struct_ov006_02154614;
struct KrakPotMenu_ov006_02157a60;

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

struct Struct_ov006_021580b8_2 {
    char unknown_0_[4];
    short unknown_4_;
    short unknown_6_;
    char unknown_8_[0xd];
    unsigned char unknown_15_;
};

struct Struct_ov006_02156e54_2 {
    char unknown_0_[0x14];
    unsigned int pOAMEntries_14_;
    char unknown_18_[0x44 - 0x18];
    int unknown_44_;
    char unknown_48_[4];
    int unknown_4c_;
    char unknown_50_[0x70 - 0x50];
};

extern "C" int func_ov006_02158080(MenuLayout_0207fdcc_2*, int);
extern "C" void func_ov006_02158054(void*, Struct_ov006_02158054*, int, int, unsigned char, unsigned char);
extern "C" void DrawKrakPotItemSprites_ov006_02154a60(Struct_ov006_02154614*);
extern "C" int func_0200fb08(Struct_02000c9c_8*);
extern "C" void ClearMenuLayoutBGScreenData_0207fcb8(MenuLayout_0207fcb8*);
extern "C" void DrawMenuLayoutWindows_0207fd00(MenuLayout_0207fd00*);
extern "C" void FillBGUnderMenuLayoutWindows_0207fe80(void*, int, int, int);
extern "C" void FlushMenuLayoutBGScreenData_0207fd44(MenuLayout_0207fd44_2*);
extern "C" int IsYesNoWindowOpen_020e28dc(YesNoWindow_020e28dc*);
extern "C" void DrawYesNoWindow_020e2794(YesNoWindow_020e2794_2*, void*);
extern "C" void DrawKrakPotMenuCursorSprite_ov006_021585c4(KrakPotMenu_ov006_02157a60*);
extern "C" void func_ov006_0215868c(KrakPotMenu_ov006_02157a60*);
extern "C" void func_ov006_021587d0(KrakPotMenu_ov006_02157a60*);
extern "C" void func_ov006_02158914(KrakPotMenu_ov006_02157a60*);
extern "C" void func_020807c4(void*, int, short*, short*);
extern "C" void* func_0203bd08();
extern "C" unsigned int func_0203be4c(void*);
extern "C" void func_02076988(int*, int, int);
extern "C" void DrawOBJSPRSprite_02075db0(Struct_02075db0*, int, int);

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
    int unknown_100_[LOW_REGION(0x48,0x4c) / 4];
    int unknown_14c_[0xc / 4];
    int stringList_158_[0x18 / 4];
    char itemNames_170_[LOW_REGION(0x18,0xc)];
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

// USA: func_ov006_021580b8
extern "C" ARM void func_ov006_021580b8(KrakPotMenu_ov006_02157a60* arg0)
{
    if (arg0->state_38f_ != 0)
    {
        if (func_ov006_02158080((MenuLayout_0207fdcc_2*)arg0->unknown_14_, 0))
            func_ov006_02158054(arg0->spriteSet_ac_, (Struct_ov006_02158054*)&arg0->pMetatiles_24_[26], 2, 0x61, 0x64, 1);
        if (func_ov006_02158080((MenuLayout_0207fdcc_2*)arg0->unknown_14_, 1))
        {
            func_ov006_02158054(arg0->spriteSet_ac_, (Struct_ov006_02158054*)&arg0->pMetatiles_24_[27], 2, 0x74, 0x66, 1);
            if (arg0->blinkTimer_42c_ > 0x1f)
                func_ov006_02158054(arg0->spriteSet_ac_, (Struct_ov006_02158054*)&arg0->pMetatiles_24_[28], 0x78, 0xb6, 0x63, 1);
        }
        else
        {
            arg0->blinkTimer_42c_ = 0;
        }
        DrawKrakPotItemSprites_ov006_02154a60(arg0->unknown_10_);
        ((BGLayer*)((BGLayer_0204b010*)arg0->unknown_54_))->PrepareIndexBuffer((void*)(0));
        void* var0 = ((void*)((BGLayer*)((BGLayer_0204af14*)arg0->unknown_54_))->GetSprite(arg0->bgSpriteIndex_397_));
        if (var0 != 0)
            ((BGLayer*)(arg0->unknown_54_))->BlitSprite((const BGLayer::Sprite*)(var0), 0, 0, 0xffff);
#if !defined(jpn)
        if (arg0->bgSpriteIndex_397_ == 1)
        {
            unsigned int var1 = func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance());
            unsigned char var2 = 1;
            switch (var1)
            {
            case 2:
                var2 = 3;
                break;
            case 4:
                var2 = 4;
                break;
            case 3:
                var2 = 5;
                break;
            case 5:
                var2 = 6;
                break;
            }
            if (var2 > 1)
                ((BGLayer*)((BGLayer_0204b8d0*)arg0->unknown_54_))->BlitSpriteByIndex(var2, 0, 0, 0x16, 2, 9, 2, 0xffff);
        }
#endif
        void* var3 = arg0->unknown_14_;
        ClearMenuLayoutBGScreenData_0207fcb8((MenuLayout_0207fcb8*)var3);
        DrawMenuLayoutWindows_0207fd00((MenuLayout_0207fd00*)var3);
        FillBGUnderMenuLayoutWindows_0207fe80(var3, 2, 1, 1);
        ((BGLayer*)(arg0->unknown_54_))->CleanIndexBufferCache((const void*)(0));
        FlushMenuLayoutBGScreenData_0207fd44((MenuLayout_0207fd44_2*)var3);
        if (arg0->unknown_394_ & 0x200)
        {
            arg0->blinkTimer_42c_ = 0;
            ((OBJSpriteSet::List*)((SpriteAnimationList_0205a254*)arg0->pSpriteList_28_))->PlaySpriteAnimation(1);
            Struct_ov006_021580b8_2* var4 = ((Struct_ov006_021580b8_2*)((OBJSpriteSet::List*)((SpriteAnimationList_0205a254*)arg0->pSpriteList_28_))->GetSprite(0));
            if (var4 != 0)
                var4->unknown_15_ &= ~8;
            var4 = ((Struct_ov006_021580b8_2*)((OBJSpriteSet::List*)((SpriteAnimationList_0205a254*)arg0->pSpriteList_28_))->GetSprite(1));
            if (var4 != 0)
                var4->unknown_15_ |= 8;
            ((OBJSpriteSet::List*)((SpriteAnimationList_0205a330*)arg0->pSpriteList_28_))->UpdateAll(arg0->unknown_34c_);
            var4 = ((Struct_ov006_021580b8_2*)((OBJSpriteSet::List*)((SpriteAnimationList_0205a254*)arg0->pSpriteList_28_))->GetSprite(1));
            if (var4 != 0)
            {
                var4->unknown_4_ = 0xd7;
                var4->unknown_6_ = 0x96;
            }
            ((OBJSpriteSet*)(arg0->spriteSet_ac_))->DrawAll();
        }
        else
        {
            Struct_ov006_021580b8_2* var5 = ((Struct_ov006_021580b8_2*)((OBJSpriteSet::List*)((SpriteAnimationList_0205a254*)arg0->pSpriteList_28_))->GetSprite(1));
            if (var5 != 0)
                var5->unknown_15_ &= ~8;
        }
        if (arg0->messageId_37e_ < 0)
        {
            if (arg0->unknown_18_ != 0 && IsYesNoWindowOpen_020e28dc((YesNoWindow_020e28dc*)arg0->unknown_18_))
                DrawYesNoWindow_020e2794((YesNoWindow_020e2794_2*)arg0->unknown_18_, arg0->spriteSet_ac_);
            else
                DrawKrakPotMenuCursorSprite_ov006_021585c4(arg0);
        }
        func_ov006_0215868c(arg0);
        func_ov006_021587d0(arg0);
        func_ov006_02158914(arg0);
        arg0->isQuantityLowered_431_ = 0;
        arg0->isQuantityRaised_430_ = 0;
    }
    if (arg0->isResultShown_3b4_ != 0)
    {
        unsigned char var6 = arg0->state_38f_;
        if (var6 != 8 && var6 != 11)
            return;
        short var7;
        short var8;
        func_020807c4(arg0->unknown_14_, 0x12, &var7, &var8);
        Struct_ov006_021580b8* var9 = &arg0->pMetatiles_24_[17];
        if (var9 != 0)
        {
            var9->positionX_14_ = (var7 + 4) << 12;
            var9->positionY_18_ = (var8 + 4) << 12;
            var9->unknown_22_ = 0x32;
            var9->unknown_26_ = 1;
            ((OBJSpriteSet*)(arg0->spriteSet_ac_))->DrawMetatile((OBJSpriteSet::Metatile*)(var9));
        }
        unsigned int var10 = func_0203be4c(func_0203bd08());
        arg0->unknown_3b8_.unknown_4c_ = 0;
        arg0->unknown_3b8_.pOAMEntries_14_ = var10 + 0x1b8;
        arg0->unknown_3b8_.unknown_44_ = 0x37;
        func_02076988((int*)&arg0->unknown_3b8_, 0x1000, 0x1000);
        DrawOBJSPRSprite_02075db0((Struct_02075db0*)&arg0->unknown_3b8_, var7 + 8, var8 + 8);
    }
}
