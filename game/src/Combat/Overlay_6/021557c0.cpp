#include <globaldefs.h>
#include <std_library_functions.h>
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

struct EffectLoader_020dbd9c {
    char unknown_0_[0x10];
    int loadState_10_;
    unsigned char isPlaying_14_;
};

struct Struct_ov006_02154614_2 {
    char unknown_0_[0x48];
    void* pItemTable_48_;
#if defined(jpn)
    char unknown_4c_[0x6f0 - 0x4c];
#else
    char unknown1_4c_[0x774 - 0x4c];
#endif
    unsigned short flags_774_;
    unsigned char unknown_776_;
    char unknown_777_[0x6];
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
    short resultItemId_2_;
    short unknown_4_[3];
    unsigned short firstIngredientCount_a_0_ : 4;
    unsigned short secondIngredientCount_a_4_ : 4;
    unsigned short thirdIngredientCount_b_0_ : 4;
    unsigned short unknown_b_4_ : 4;
    unsigned int unknown_c_0_ : 20;
    unsigned int category_e_4_ : 8;
    unsigned int unknown_f_4_ : 4;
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

struct Struct_ov000_02171c04 {
    unsigned char unknown_0_[8];
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 28;
    unsigned char unknown_c_[0xc];
    short itemId_18_;
    unsigned char unknown_1a_[6];
};

struct Struct_ov000_02171c04_2 {
    unsigned char unknown_0_[0x194];
    Struct_ov000_02171c04 equipment_194_[8];
};

struct Struct_ov006_021557c0 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_0201099c_3;
struct ItemTable_0201099c_10;

extern "C" void __clear(void* arg0, int arg1);
#if defined(jpn)
extern "C" int func_020e12ec(char* arg0, const char* arg1);
#define data_ov006_0215ff5c data_ov006_021612c0
#endif
extern "C" void func_020de848(void* arg0);
extern "C" int LoadItemTableById_020de980(void* itemTable, void* allocator, void* fileData, int fileSize, int itemId);
extern "C" void* FindItemData_020dedd0(ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void SetItemInfoPanelShown_ov023_021dcd90(Struct_ov006_02154614_2* panel, unsigned char isShown);
extern "C" void SetItemInfoPanelItem_ov023_021dcae0(Struct_ov006_02154614_2* panel, int itemId);
extern "C" void func_ov023_021dced4(Struct_ov006_02154614_2* arg0, unsigned char arg1);
extern "C" const char** FindNounInTable_020e5294(void* nounTable, int nounId);
extern "C" void ExpandInflectionTags_020e4864(const char* text, char* buffer, int isIndefinite, int arg3, int arg4, int grammaticalCase);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void func_ov023_021dceac(char* arg0, int arg1, int arg2, unsigned char arg3, unsigned char arg4, unsigned char arg5);

extern unsigned char data_ov006_0215ff5c[8];

// USA: LoadKrakPotItemInfo_ov006_021557c0
extern "C" ARM void LoadKrakPotItemInfo_ov006_021557c0(Struct_ov006_02154614* krakPotMainScreen) {
    if (!(krakPotMainScreen->flags_ae2_ & 2) || krakPotMainScreen->itemInfoPanel_ae4_.unknown_776_ == 0)
        return;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    short ingredientId = krakPotMainScreen->ingredientId_12b8_;
    if (ingredientId > 0) {
        if (krakPotMainScreen->itemInfoLoadStep_ade_ == 0) {
            short fileStringId = krakPotMainScreen->itemCategory_12ba_ + 0x26;
#if defined(jpn)
            const char* filenameTemplate = (const char*)((int)((StringList*)((Struct_0201099c_3*)krakPotMainScreen->pStringList_1b0_))->GetString(fileStringId));
            char filename[0x40];
            func_020e12ec(filename, filenameTemplate);
            krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadGP1(filename, 0);
#else
            short gp2StringId = krakPotMainScreen->itemCategory_12ba_ + 0x64;
            const char* innerFile = (const char*)((int)((StringList*)((Struct_0201099c_3*)krakPotMainScreen->pStringList_1b0_))->GetString(fileStringId));
            const char* gp2 = (const char*)((int)((StringList*)((Struct_0201099c_3*)krakPotMainScreen->pStringList_1b0_))->GetString(gp2StringId));
            krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadFileInGP2(gp2, innerFile, 0);
#endif
            krakPotMainScreen->itemInfoLoadStep_ade_++;
        }
        if (krakPotMainScreen->itemInfoLoadStep_ade_ == 1) {
            if (backgroundLoader->GetTaskStatus(krakPotMainScreen->loadTaskId_ad4_) == 0)
                return;
            void* fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(krakPotMainScreen->loadTaskId_ad4_, &fileData, &fileSize);
            krakPotMainScreen->pNextItemDataAllocator_188_->Reset();
            short itemId = krakPotMainScreen->ingredientId_12b8_;
            func_020de848(krakPotMainScreen->itemTable_1288_);
            LoadItemTableById_020de980(krakPotMainScreen->itemTable_1288_, krakPotMainScreen->pNextItemDataAllocator_188_, fileData, fileSize, itemId);
            krakPotMainScreen->itemInfoPanel_ae4_.flags_774_ &= ~0x1000;
            krakPotMainScreen->itemInfoPanel_ae4_.pItemTable_48_ = krakPotMainScreen->itemTable_1288_;
            SetItemInfoPanelShown_ov023_021dcd90(&krakPotMainScreen->itemInfoPanel_ae4_, 1);
            backgroundLoader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
            krakPotMainScreen->pLoadedItemData_1dc_ = FindItemData_020dedd0((ItemTable_0201099c_10*)krakPotMainScreen->itemTable_1288_, itemId);
            krakPotMainScreen->flags_ae2_ &= ~2;
            krakPotMainScreen->flags_ae2_ |= 0x40;
            SetItemInfoPanelItem_ov023_021dcae0(&krakPotMainScreen->itemInfoPanel_ae4_, krakPotMainScreen->ingredientId_12b8_);
            return;
        }
    } else if (ingredientId == -1) {
        krakPotMainScreen->flags_ae2_ &= ~2;
        krakPotMainScreen->flags_ae2_ |= 0x40;
        krakPotMainScreen->itemInfoPanel_ae4_.flags_774_ &= ~0x1000;
        SetItemInfoPanelShown_ov023_021dcd90(&krakPotMainScreen->itemInfoPanel_ae4_, 1);
        SetItemInfoPanelItem_ov023_021dcae0(&krakPotMainScreen->itemInfoPanel_ae4_, krakPotMainScreen->ingredientId_12b8_);
        return;
    }

    if (krakPotMainScreen->itemInfoLoadStep_ade_ == 0) {
#if defined(jpn)
        short fileStringId = 0x26;
        fileStringId += krakPotMainScreen->pRequestedRecipe_1b8_->category_e_4_;
        const char* filenameTemplate = (const char*)((int)((StringList*)((Struct_0201099c_3*)krakPotMainScreen->pStringList_1b0_))->GetString(fileStringId));
        char filename[0x40];
        func_020e12ec(filename, filenameTemplate);
        krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadGP1(filename, 0);
#else
        short gp2StringId = 0x64;
        short fileStringId = 0x26;
        gp2StringId += krakPotMainScreen->pRequestedRecipe_1b8_->category_e_4_;
        fileStringId += krakPotMainScreen->pRequestedRecipe_1b8_->category_e_4_;
        const char* innerFile = (const char*)((int)((StringList*)((Struct_0201099c_3*)krakPotMainScreen->pStringList_1b0_))->GetString(fileStringId));
        const char* gp2 = (const char*)((int)((StringList*)((Struct_0201099c_3*)krakPotMainScreen->pStringList_1b0_))->GetString(gp2StringId));
        krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadFileInGP2(gp2, innerFile, 0);
#endif
        krakPotMainScreen->itemInfoLoadStep_ade_++;
    } else if (krakPotMainScreen->itemInfoLoadStep_ade_ == 1) {
        if (backgroundLoader->GetTaskStatus(krakPotMainScreen->loadTaskId_ad4_) == 0)
            return;
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(krakPotMainScreen->loadTaskId_ad4_, &fileData, &fileSize);
        if (fileData != 0) {
            krakPotMainScreen->pNextItemDataAllocator_188_->Reset();
            func_020de848(krakPotMainScreen->itemTable_1288_);
            LoadItemTableById_020de980(krakPotMainScreen->itemTable_1288_, krakPotMainScreen->pNextItemDataAllocator_188_, fileData, fileSize, krakPotMainScreen->pRequestedRecipe_1b8_->resultItemId_2_);
            krakPotMainScreen->pLoadedItemData_1dc_ = FindItemData_020dedd0((ItemTable_0201099c_10*)krakPotMainScreen->itemTable_1288_, krakPotMainScreen->pRequestedRecipe_1b8_->resultItemId_2_);
        }
        backgroundLoader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
        krakPotMainScreen->loadTaskId_ad4_ = -1;
        krakPotMainScreen->itemInfoLoadStep_ade_ = 3;
    } else if (krakPotMainScreen->itemInfoLoadStep_ade_ == 3) {
        krakPotMainScreen->pShownRecipe_1b4_ = krakPotMainScreen->pRequestedRecipe_1b8_;
        SafeAllocator* previousAllocator = krakPotMainScreen->pItemDataAllocator_184_;
        krakPotMainScreen->pItemDataAllocator_184_ = krakPotMainScreen->pNextItemDataAllocator_188_;
        krakPotMainScreen->pNextItemDataAllocator_188_ = previousAllocator;
        krakPotMainScreen->itemInfoPanel_ae4_.pItemTable_48_ = krakPotMainScreen->itemTable_1288_;
        SetItemInfoPanelShown_ov023_021dcd90(&krakPotMainScreen->itemInfoPanel_ae4_, 1);
        const char* ingredientNames[3] = {0};
        if (krakPotMainScreen->pItemNames_1ac_ != 0) {
#if defined(jpn)
            ingredientNames[0] = (const char*)((int)((StringList*)((Struct_0201099c_3*)krakPotMainScreen->pItemNames_1ac_))->GetString(krakPotMainScreen->pRequestedRecipe_1b8_->unknown_4_[0]));
            ingredientNames[1] = (const char*)((int)((StringList*)((Struct_0201099c_3*)krakPotMainScreen->pItemNames_1ac_))->GetString(krakPotMainScreen->pRequestedRecipe_1b8_->unknown_4_[1]));
            ingredientNames[2] = (const char*)((int)((StringList*)((Struct_0201099c_3*)krakPotMainScreen->pItemNames_1ac_))->GetString(krakPotMainScreen->pRequestedRecipe_1b8_->unknown_4_[2]));
#else
            memset(krakPotMainScreen->unknown_0_, 0, sizeof(krakPotMainScreen->unknown_0_));
            const char** noun = FindNounInTable_020e5294(krakPotMainScreen->pItemNames_1ac_, krakPotMainScreen->pRequestedRecipe_1b8_->unknown_4_[0]);
            if (noun != 0) {
                ExpandInflectionTags_020e4864(*noun, krakPotMainScreen->unknown_0_[0], 1, 0, 0, 0);
                ingredientNames[0] = krakPotMainScreen->unknown_0_[0];
            }
            noun = FindNounInTable_020e5294(krakPotMainScreen->pItemNames_1ac_, krakPotMainScreen->pRequestedRecipe_1b8_->unknown_4_[1]);
            if (noun != 0) {
                ExpandInflectionTags_020e4864(*noun, krakPotMainScreen->unknown_0_[1], 1, 0, 0, 0);
                ingredientNames[1] = krakPotMainScreen->unknown_0_[1];
            }
            noun = FindNounInTable_020e5294(krakPotMainScreen->pItemNames_1ac_, krakPotMainScreen->pRequestedRecipe_1b8_->unknown_4_[2]);
            if (noun != 0) {
                ExpandInflectionTags_020e4864(*noun, krakPotMainScreen->unknown_0_[2], 1, 0, 0, 0);
                ingredientNames[2] = krakPotMainScreen->unknown_0_[2];
            }
#endif
        }
        unsigned char equippedCounts[3] = {0};
        GameState* gameState = GameState::GetInstance();
        Struct_ov006_021557c0* party = (Struct_ov006_021557c0*)GetParty_02010828(gameState);
        for (int i = 0; i < party->memberCount_f7c_; i++) {
            char* characterBase = (char*)GetPartyMemberBaseByIndex_0200ff1c(gameState, party->memberObjectIndices_f78_[i]);
            if (characterBase != 0) {
                for (int j = 0; j < 8; j++) {
                    Struct_ov000_02171c04_2* characterData = *(Struct_ov000_02171c04_2**)(characterBase
#if defined(jpn)
                        + 0x144
#else
                        + 0x150
#endif
                    );
                    Struct_ov000_02171c04* equippedItem = &characterData->equipment_194_[data_ov006_0215ff5c[j]];
                    if (equippedItem != 0) {
                        int isEquipment = equippedItem->category_8_0_ <= 7;
                        if (isEquipment) {
                            if (krakPotMainScreen->pRequestedRecipe_1b8_->unknown_4_[0] == equippedItem->itemId_18_)
                                equippedCounts[0]++;
                            if (krakPotMainScreen->pRequestedRecipe_1b8_->unknown_4_[1] == equippedItem->itemId_18_)
                                equippedCounts[1]++;
                            if (krakPotMainScreen->pRequestedRecipe_1b8_->unknown_4_[2] == equippedItem->itemId_18_)
                                equippedCounts[2]++;
                        }
                    }
                }
            }
        }
        func_ov023_021dceac((char*)&krakPotMainScreen->itemInfoPanel_ae4_, 0, (int)ingredientNames[0], krakPotMainScreen->pRequestedRecipe_1b8_->firstIngredientCount_a_0_, krakPotMainScreen->pIngredientHeldCounts_1a8_[0], equippedCounts[0]);
        func_ov023_021dceac((char*)&krakPotMainScreen->itemInfoPanel_ae4_, 1, (int)ingredientNames[1], krakPotMainScreen->pRequestedRecipe_1b8_->secondIngredientCount_a_4_, krakPotMainScreen->pIngredientHeldCounts_1a8_[1], equippedCounts[1]);
        func_ov023_021dceac((char*)&krakPotMainScreen->itemInfoPanel_ae4_, 2, (int)ingredientNames[2], krakPotMainScreen->pRequestedRecipe_1b8_->thirdIngredientCount_b_0_, krakPotMainScreen->pIngredientHeldCounts_1a8_[2], equippedCounts[2]);
        func_ov023_021dced4(&krakPotMainScreen->itemInfoPanel_ae4_, 1);
        int isMade = 0;
        if (krakPotMainScreen->pRecipeState_1c0_ != 0 && krakPotMainScreen->pRecipeState_1c0_->isMade_2_0_)
            isMade = 1;
        if (isMade)
            krakPotMainScreen->itemInfoPanel_ae4_.flags_774_ &= ~0x1000;
        else
            krakPotMainScreen->itemInfoPanel_ae4_.flags_774_ |= 0x1000;
        SetItemInfoPanelItem_ov023_021dcae0(&krakPotMainScreen->itemInfoPanel_ae4_, krakPotMainScreen->pRequestedRecipe_1b8_->resultItemId_2_);
        krakPotMainScreen->pShownItemData_1d8_ = krakPotMainScreen->pLoadedItemData_1dc_;
        krakPotMainScreen->pLoadedItemData_1dc_ = 0;
        krakPotMainScreen->itemInfoLoadStep_ade_ = 0;
        krakPotMainScreen->flags_ae2_ &= ~2;
        krakPotMainScreen->flags_ae2_ |= 0x44;
    }
}
