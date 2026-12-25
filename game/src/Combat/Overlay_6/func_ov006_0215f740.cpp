#include <globaldefs.h>

#if defined(jpn)
#define data_ov006_02160030 data_ov006_02161384
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif

struct Struct_ov006_02154614;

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

struct Struct_ov006_02160030 {
    int itemCategories_0_[9];
};

extern "C" short* func_ov006_0215919c(void* arg0);
extern "C" void func_ov006_02155710(Struct_ov006_02154614* arg0, short arg1, signed char arg2);

extern "C" const Struct_ov006_02160030 data_ov006_02160030;

// USA: ShowCursorIngredientInfo_ov006_0215f740
extern "C" ARM void ShowCursorIngredientInfo_ov006_0215f740(KrakPotMenu_ov006_02157a60* menu) {
    short* itemIds = func_ov006_0215919c(menu);
    if (itemIds == 0)
        return;
    unsigned short entryIndex = (unsigned short)(menu->page_388_ * 8);
    entryIndex += menu->unknown_364_ - 0x64;
    Struct_ov006_02160030 itemCategoryTable = data_ov006_02160030;
    short categoryIndex = menu->categoryTextId_362_ - 0x5b;
    if (categoryIndex < 0)
        categoryIndex = 0;
    if (categoryIndex > 8)
        categoryIndex = 8;
    func_ov006_02155710(*(Struct_ov006_02154614**)((char*)menu + LOW_REGION(8, 0x10)), itemIds[entryIndex], itemCategoryTable.itemCategories_0_[categoryIndex]);
}
