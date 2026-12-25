#include <globaldefs.h>

struct Struct_ov006_02154614;
struct MenuLayout_02081164;
struct MenuLayout_0207fdcc_2;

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
    char unknown_54_[0x20];
    char unknown_74_[0x28];
    char unknown_9c_[0xc];
    unsigned short repeatedKey_a8_;
    unsigned char unknown_aa_;
    char unknown_ab_[0x54];
    char unknown_ff_[0x4c];
    char unknown_14b_[0xc];
    char unknown_157_[0x18];
    char unknown_16f_[0xc];
    char unknown_17b_[4][0x74];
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
    char unknown_3b8_[0x70];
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

extern "C" void SetMenuLayoutTextStringId_0208103c(void* menuLayout, int textId, int stringId);
extern "C" void CenterMenuLayoutText_0208108c(void* menuLayout, int textId);
extern "C" void SetMenuLayoutWindowFrameless_02081164(MenuLayout_02081164* menuLayout, int windowId, int isFrameless);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void ShowMenuLayoutWindow_02080c20(MenuLayout_0207fdcc_2* menuLayout, int windowId);

// USA: func_ov006_0215fb7c
extern "C" ARM void func_ov006_0215fb7c(KrakPotMenu_ov006_02157a60* arg0) {
#if defined(jpn)
    void* var0 = *(void**)((char*)arg0 + 0xc);
#else
    void* var0 = arg0->unknown_14_;
#endif
    short var1 = 0x2f;
    switch (arg0->unknown_366_)
    {
    case 0x28:
        var1 = 0x15;
        break;
    case 0x27:
        var1 = 0x14;
        break;
    }
    switch (arg0->subcategoryTextId_368_)
    {
    case 0x48:
        var1 = 0x1d;
        break;
    case 0x49:
        var1 = 0x1e;
        break;
    case 0x4a:
        var1 = 0x1f;
        break;
    case 0x4b:
        var1 = 0x20;
        break;
    case 0x4c:
        var1 = 0x21;
        break;
    case 0x4d:
        var1 = 0x22;
        break;
    case 0x4e:
        var1 = 0x23;
        break;
    case 0x4f:
        var1 = 0x24;
        break;
    case 0x50:
        var1 = 0x25;
        break;
    case 0x51:
        var1 = 0x26;
        break;
    case 0x52:
        var1 = 0x27;
        break;
    case 0x53:
        var1 = 0x28;
        break;
    case 0x40:
        var1 = 0x17;
        break;
    case 0x41:
        var1 = 0x18;
        break;
    case 0x42:
        var1 = 0x19;
        break;
    case 0x43:
        var1 = 0x1a;
        break;
    case 0x44:
        var1 = 0x1b;
        break;
    case 0x45:
        var1 = 0x1c;
        break;
    }
    SetMenuLayoutTextStringId_0208103c(var0, 0x59, var1);
    CenterMenuLayoutText_0208108c(var0, 0x59);
    SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164*)var0, 0xe, 1);
    OpenMenuLayoutWindow_020813ec(var0, 0xe);
    SetMenuLayoutWindowPalette_02080c68(var0, 0xe, 2);
    ShowMenuLayoutWindow_02080c20((MenuLayout_0207fdcc_2*)var0, 0xe);
}
