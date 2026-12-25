#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif



struct BGLayer_02020cb8;
struct Struct_ov006_021536e0;
struct KeyRepeat_02081ee4;
struct RepeatedKey_02081ee4_2;
struct Struct_02071be8;
struct StringTable_0201099c_14;
struct Struct_ov006_02157a60_2;

extern "C" void* func_0205ec34();
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void func_ov006_021536e0(Struct_ov006_021536e0*);
extern "C" void InitKeyRepeat_02081ee4(KeyRepeat_02081ee4*, RepeatedKey_02081ee4_2*);
extern "C" void ResetLayout_ov023_021e20c0(void*);
extern "C" void ResetAlchemyRecipeList_02071be8(Struct_02071be8*);
extern "C" void func_ov006_02157c78(Struct_ov006_02157a60_2*);

struct Struct_ov005_0215840c_2 {
    char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
};

class GameObject {
public:
    char unknown_0_[R(0x144, 0x150)];
    Struct_ov005_0215840c_2* unknown_150_;
};

class GameState {
public:
    static GameState* GetInstance();
    GameObject* GetProtagonist();
};

struct Struct_ov003_021594c4 {
    int unknown_0_[0x20 / 4];
};

struct Struct_ov006_02156f04 {
    int unknown_0_[0x74 / 4];
};

struct KrakPotMenu_ov006_02157a60 {
#if !defined(jpn)
    int unknown_0_;
    char** pRowNames_4_;
#endif
    void* unknown_8_;
    void* pAllocators_c_;
    void* unknown_10_;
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
    Struct_ov003_021594c4 unknown_54_;
    int unknown_74_[0x28 / 4];
    int unknown_9c_[0xc / 4];
    unsigned short repeatedKey_a8_;
    unsigned char unknown_aa_;
    int spriteSet_ac_[0x54 / 4];
    int unknown_100_[R(0x48, 0x4c) / 4];
    int unknown_14c_[0xc / 4];
    int stringList_158_[0x18 / 4];
    char itemNames_170_[R(0x18, 0xc)];
    Struct_ov006_02156f04 unknown_17c_[4];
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

// USA: InitKrakPotMenu_ov006_02157a60
extern "C" ARM void InitKrakPotMenu_ov006_02157a60(KrakPotMenu_ov006_02157a60* menu)
{
    char* flagManager = (char*)func_0205ec34();
    if (!func_0206dfb0((int)flagManager, (unsigned char*)(flagManager + 0x8c), 0x777))
        SetFlag_0206df6c(flagManager, (unsigned char*)(flagManager + 0x8c), 0x777, 1);
#if !defined(jpn)
    menu->unknown_0_ = 0;
#endif
    menu->isResultShown_3b4_ = 0;
    menu->spriteLoadTaskId_428_ = -1;
    menu->waitCount_42d_ = 0;
    menu->nextStep_42e_ = 0;
    menu->unknown_8_ = 0;
    menu->pAllocators_c_ = 0;
    menu->unknown_10_ = 0;
    menu->unknown_14_ = 0;
    menu->unknown_18_ = 0;
    menu->unknown_1c_ = 0;
    menu->pTextWindows_20_ = 0;
    menu->pMetatiles_24_ = 0;
    menu->pSpriteList_28_ = 0;
    menu->pFirstRecipe_2c_ = 0;
    menu->pPageFirstRecipe_30_ = 0;
    menu->pRecipe_34_ = 0;
    menu->unknown_38_ = 0;
    menu->pCursorTextId_44_ = 0;
    menu->unknown_48_ = 0;
    menu->unknown_4c_ = 0;
    menu->pEntryCounts_50_ = 0;
    ((BGLayer*)((BGLayer_02020cb8*)&menu->unknown_54_))->Reset();
    func_ov006_021536e0((Struct_ov006_021536e0*)menu->unknown_74_);
    InitKeyRepeat_02081ee4((KeyRepeat_02081ee4*)menu->unknown_9c_, (RepeatedKey_02081ee4_2*)&menu->repeatedKey_a8_);
    ((OBJSpriteSet*)((char*)menu->spriteSet_ac_))->Reset();
    ResetLayout_ov023_021e20c0(menu->unknown_100_);
    ResetAlchemyRecipeList_02071be8((Struct_02071be8*)menu->unknown_14c_);
    ((StringList*)((StringTable_0201099c_14*)menu->stringList_158_))->Reset();
    for (unsigned char i = 0; i < 4; i++)
        func_ov006_02157c78((Struct_ov006_02157a60_2*)&menu->unknown_17c_[i]);
    menu->cursorFlags_350_ = 0;
    menu->loadTaskId_354_ = -1;
    menu->unknown_358_ = -1;
    menu->recipeCount_35c_ = 0;
    menu->previousCursorTextId_35e_ = -1;
    menu->mainMenuTextId_360_ = -1;
    menu->categoryTextId_362_ = -1;
    menu->unknown_364_ = -1;
    menu->unknown_366_ = -1;
    menu->subcategoryTextId_368_ = -1;
    menu->recipeTextId_36a_ = -1;
    menu->yesNoTextId_36c_ = -1;
    menu->activeWindowId_36e_ = -1;
    menu->unknown_370_ = -1;
    menu->unknown_372_[2] = 0;
    menu->unknown_372_[1] = 0;
    menu->unknown_372_[0] = 0;
    menu->ingredientIds_378_[2] = -1;
    menu->ingredientIds_378_[1] = menu->ingredientIds_378_[2];
    menu->ingredientIds_378_[0] = menu->ingredientIds_378_[1];
    menu->messageId_37e_ = -1;
    menu->unknown_380_ = 0;
    menu->recipeChance_382_ = 0;
    menu->categoryFilter_384_ = -1;
    menu->subcategoryFilter_385_ = -1;
    menu->sortOrder_386_ = 0;
    menu->batchCount_387_ = 0;
    menu->page_388_ = 0;
    menu->pageCount_389_ = 0;
    menu->ingredientCategory_38a_ = 0;
    menu->quantity_38b_ = 0;
    menu->unknown_38c_[2] = 0;
    menu->unknown_38c_[1] = 0;
    menu->unknown_38c_[0] = 0;
    menu->state_38f_ = 0;
    menu->step_390_ = 0;
    menu->unknown_391_ = 0;
    menu->messageStep_392_ = 0;
    menu->touchRepeatTimer_393_ = 0;
    menu->unknown_394_ = 0;
    menu->protagonistGender_396_ = 0;
    menu->bgSpriteIndex_397_ = 0;
    menu->protagonistGender_396_ = GameState::GetInstance()->GetProtagonist()->unknown_150_->gender_49c_0_;
    menu->textSoundType_39c_ = 0;
    menu->hasTextSound_3a4_ = 1;
    menu->textSoundTimer_3a8_ = 0;
    menu->isTextSoundPlayed_3ac_ = 0;
    menu->messageTextSoundMode_3b0_ = -1;
    menu->isJinglePlaying_42f_ = 0;
    menu->isQuantityRaised_430_ = menu->isQuantityLowered_431_ = 0;
    menu->isItemInfoPanelHideRequested_432_ = 0;
    menu->isCloseRequested_433_ = 0;
    menu->hasHostDisconnected_434_ = 0;
    menu->blinkTimer_42c_ = 0;
}
