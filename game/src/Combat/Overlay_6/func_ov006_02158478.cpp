#if defined(jpn)
#define R(j,u) (j)
#define data_ov011_021889a0 data_ov011_02189700
#define data_ov013_02187dd8 data_ov013_02188cf0
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Graphics/BGLayer.h"
#if defined(jpn)
#define func_ov006_02154fe4 func_ov006_02156730
#endif

struct MenuLayout_0207fdcc_2;
struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct Struct_ov006_02155480_2;
struct YesNoWindow_020e28dc;
struct DisplayWindow_020439b0;
struct YesNoWindow_020e2834;
struct MenuLayout_0207fd88;
struct Struct_ov006_02154614;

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
    char unknown_0_[0x14];
    unsigned int pOAMEntries_14_;
    char unknown_18_[0x44 - 0x18];
    int unknown_44_;
    char unknown_48_[4];
    int unknown_4c_;
    char unknown_50_[0x70 - 0x50];
};

struct Struct_ov003_021594c4 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char screenBlockCount_1d_;
    char unknown_1e_[2];
};

struct Struct_ov006_02158478 {
    char unknown_0_[0xac];
    short tileX_ac_;
    short tileY_ae_;
};

extern "C" void* GetSubBG0ScreenBase();
extern "C" void* memset(void*, int, unsigned int);
extern "C" int func_ov006_02158080(MenuLayout_0207fdcc_2*, int);
extern "C" Struct_ov006_02158478* FindMenuLayoutWindow_02081da8(MenuLayout_0207fdcc_2*, int);
extern "C" void func_ov006_02154fe4(Struct_ov006_02154614*);
extern "C" void func_ov006_02155480(Struct_ov006_02155480_2*);
extern "C" int SetKrakPotRecipeShown_ov006_021570fc(Struct_ov006_02154614*, int);
extern "C" int IsYesNoWindowOpen_020e28dc(YesNoWindow_020e28dc*);
extern "C" void SetDisplayWindowEnabled_020e2cc4(DisplayWindow_020439b0*, int);
extern "C" void ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834(YesNoWindow_020e2834*);
extern "C" void CopyMenuLayoutBGScreenDataToVRAM_0207fd88(MenuLayout_0207fd88*);

struct KrakPotMenu_ov006_02157a60 {
    int unknown_0_;
    char** pRowNames_4_;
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

// USA: CopyKrakPotMenuToVRAM_ov006_02158478
extern "C" ARM void CopyKrakPotMenuToVRAM_ov006_02158478(KrakPotMenu_ov006_02157a60* menu)
{
    if (menu->state_38f_ == 0)
        return;
    unsigned short* screenBase = (unsigned short*)GetSubBG0ScreenBase();
    memset(screenBase, 0, 0x800);
    if (func_ov006_02158080((MenuLayout_0207fdcc_2*)R(*(void**)((char*)menu+0xc),menu->unknown_14_), 1))
    {
        Struct_ov006_02158478* textWindow = FindMenuLayoutWindow_02081da8((MenuLayout_0207fdcc_2*)R(*(void**)((char*)menu+0xc),menu->unknown_14_), 1);
        if (textWindow == 0)
            return;
        short tileX;
        short tileY;
        void* windowSprite = (char*)textWindow + 0xc8;
        if (windowSprite == 0)
            return;
        tileX = textWindow->tileX_ac_;
        tileY = textWindow->tileY_ae_;
        Struct_ov003_021594c4 bgLayer;
        ((BGLayer*)((BGLayer_02020cb8*)&bgLayer))->Reset();
        bgLayer.isSubScreen_1c_0_ = 1;
        bgLayer.bgIndex_1c_4_ = 0;
        *(unsigned short**)&bgLayer.unknown_0_[0x14] = screenBase;
        ((BGLayer*)((BGLayer_02020cb8_5*)&bgLayer))->SetOffset(0, 0);
        ((BGLayer*)(&bgLayer))->BlitSprite((const BGLayer::Sprite*)(windowSprite), tileX, tileY, 0xffff);
    }
    func_ov006_02154fe4(R(*(Struct_ov006_02154614**)((char*)menu+8),menu->unknown_10_));
    if (menu->isItemInfoPanelHideRequested_432_ != 0)
    {
        func_ov006_02155480((Struct_ov006_02155480_2*)R(*(Struct_ov006_02154614**)((char*)menu+8),menu->unknown_10_));
        SetKrakPotRecipeShown_ov006_021570fc(R(*(Struct_ov006_02154614**)((char*)menu+8),menu->unknown_10_), 1);
        menu->isItemInfoPanelHideRequested_432_ = 0;
    }
    ((BGLayer*)(R((int*)((char*)menu+0x4c),menu->unknown_54_)))->UploadIndexBuffer((const void*)(0));
    if (R(*(void**)((char*)menu+0x10),menu->unknown_18_) != 0)
    {
        void* yesNoCanvasWindow = *(void**)((char*)R(*(void**)((char*)menu+0x10),menu->unknown_18_) + 0x10);
        SetDisplayWindowEnabled_020e2cc4((DisplayWindow_020439b0*)((char*)yesNoCanvasWindow + 0x28), IsYesNoWindowOpen_020e28dc((YesNoWindow_020e28dc*)R(*(void**)((char*)menu+0x10),menu->unknown_18_)));
        ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834((YesNoWindow_020e2834*)R(*(void**)((char*)menu+0x10),menu->unknown_18_));
    }
    if (R(*(void**)((char*)menu+0xc),menu->unknown_14_) != 0)
        CopyMenuLayoutBGScreenDataToVRAM_0207fd88((MenuLayout_0207fd88*)R(*(void**)((char*)menu+0xc),menu->unknown_14_));
}
