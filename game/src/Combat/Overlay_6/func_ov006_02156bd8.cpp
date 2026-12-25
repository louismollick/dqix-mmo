#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov006_02156bd8_1908 = 0x6f0 };
#else
enum { Enum_ov006_02156bd8_1908 = 0x774 };
#endif

#include <std_library_functions.h>
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

struct EffectLoader_020dbd9c {
    char unknown_0_[0x10];
    int loadState_10_;
    unsigned char isPlaying_14_;
};

struct Struct_ov006_02154614_2 {
    char unknown_0_[Enum_ov006_02156bd8_1908];
    unsigned short flags_774_;
    char unknown_776_[0x7];
    signed char unknown_77d_;
    char unknown_77e_[0x1d];
    unsigned char unknown_79b_0_ : 1;
    unsigned char unknown_79b_1_ : 1;
};

struct Struct_ov006_02156e54 {
    char unknown_0_[0x7c];
};

struct Struct_ov006_021537d0 {
    short recipeId_0_;
};

struct Struct_ov006_021555b0 {
    short unknown_0_;
    unsigned short isMade_2_0_ : 1;
    unsigned short isKnown_2_1_ : 1;
    unsigned short unknown_2_2_ : 14;
};

struct Struct_ov006_02154614 {
#if !defined(jpn)
    char unknown_0_[3][0x80];
#endif
    SafeAllocator* unknown_180_;
    SafeAllocator* pItemDataAllocator_184_;
    SafeAllocator* pNextItemDataAllocator_188_;
    SafeAllocator unknown_18c_;
    void* unknown_1a0_;
    void* unknown_1a4_;
    unsigned char* pIngredientHeldCounts_1a8_;
    void* pItemNames_1ac_;
    void* pStringList_1b0_;
    Struct_ov006_021537d0* pShownRecipe_1b4_;
    Struct_ov006_021537d0* pRequestedRecipe_1b8_;
    int unknown_1bc_;
    Struct_ov006_021555b0* pRecipeState_1c0_;
    unsigned char* unknown_1c4_;
    void* unknown_1c8_;
    void* unknown_1cc_;
    void* unknown_1d0_;
    void* unknown_1d4_;
    void* pShownItemData_1d8_;
    void* pLoadedItemData_1dc_;
    void* unknown_1e0_;
    char unknown_1e4_[0x54];
    Object3D unknown_238_;
    Object3D potObject_2e4_;
    Object3D unknown_390_;
    Object3D effectObject_43c_;
    Object3D itemPositionObject_4e8_;
    char unknown_594_[0x38];
    char unknown_5cc_[0x2c8];
    Struct_ov006_02156e54 itemSprites_894_[4];
    SafeAllocator unknown_a84_[4];
    int loadTaskId_ad4_;
    int bgLoadTaskId_ad8_;
    unsigned char unknown_adc_;
    unsigned char unknown_add_;
    unsigned char itemInfoLoadStep_ade_;
    unsigned char bgLoadStep_adf_;
    unsigned char unknown_ae0_;
    unsigned char animationStep_ae1_;
    unsigned short flags_ae2_;
    Struct_ov006_02154614_2 itemInfoPanel_ae4_;
    SafeAllocator* unknown_1280_;
    SafeAllocator* unknown_1284_;
    char itemTable_1288_[0x18];
    EffectLoader_020dbd9c unknown_12a0_;
    short ingredientId_12b8_;
    signed char itemCategory_12ba_;
    unsigned char unknown_12bb_;
    unsigned char unknown_12bc_;
    unsigned char unknown_12bd_;
};

struct PacEntry_02020cb8_4;
struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_6;

struct Struct_ov003_021594c4 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char screenBlockCount_1d_;
    char unknown_1e_[2];
};

extern "C" void SetItemInfoPanelShown_ov023_021dcd90(Struct_ov006_02154614_2* panel, unsigned char isShown);

extern char gAlchemyEmblemBGPath_ov006_021601b6[];
extern char gAlchemyPotRoomBGPath_ov006_021601cc[];

// USA: LoadKrakPotMainScreenBG_ov006_02156bd8
extern "C" ARM void LoadKrakPotMainScreenBG_ov006_02156bd8(Struct_ov006_02154614* krakPotMainScreen) {
    if (!(krakPotMainScreen->flags_ae2_ & 1))
        return;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (krakPotMainScreen->bgLoadStep_adf_ == 0) {
        if (krakPotMainScreen->flags_ae2_ & 8)
            krakPotMainScreen->bgLoadTaskId_ad8_ = backgroundLoader->QueueLoadFile(gAlchemyEmblemBGPath_ov006_021601b6, 0);
        else
            krakPotMainScreen->bgLoadTaskId_ad8_ = backgroundLoader->QueueLoadFile(gAlchemyPotRoomBGPath_ov006_021601cc, 0);
        SetItemInfoPanelShown_ov023_021dcd90(&krakPotMainScreen->itemInfoPanel_ae4_, 0);
        krakPotMainScreen->bgLoadStep_adf_++;
    } else if (krakPotMainScreen->bgLoadStep_adf_ == 1) {
        if (backgroundLoader->GetTaskStatus(krakPotMainScreen->bgLoadTaskId_ad8_)) {
            void* filename;
            void* pac;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(krakPotMainScreen->bgLoadTaskId_ad8_, &pac, &fileSize);
            int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pac));
            Struct_ov003_021594c4 bgLayer;
            ((BGLayer*)((BGLayer_02020cb8*)&bgLayer))->Reset();
            ((BGLayer*)((unsigned char*)&bgLayer))->ConfigureTextMode(0);
            bgLayer.isSubScreen_1c_0_ = 0;
            bgLayer.bgIndex_1c_4_ = 3;
            ((BGLayer*)(&bgLayer))->SetPriority(3);
            ((BGLayer*)((BGLayer_02020cb8_5*)&bgLayer))->SetOffset(0, 0);
            for (int i = 0; i < fileCount; i++) {
                int memberSize;
                void* fileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pac), i, (const char**)(&filename), (unsigned int*)(&memberSize));
                if (fileData != 0) {
                    ((BGLayer*)(&bgLayer))->ProcessGraphicsFileMetadata((const void*)((char*)fileData));
                    ((BGLayer*)((BGLayer_02020cb8_6*)&bgLayer))->StageGraphicsFileBuffer((const void*)((char*)fileData));
                }
            }
            backgroundLoader->RemoveTask(krakPotMainScreen->bgLoadTaskId_ad8_);
            krakPotMainScreen->bgLoadTaskId_ad8_ = -1;
            krakPotMainScreen->bgLoadStep_adf_ = 0;
            krakPotMainScreen->flags_ae2_ &= ~1;
            krakPotMainScreen->flags_ae2_ &= ~4;
        }
    }
}
