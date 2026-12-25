#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov006_0215a384_12 = 4, Enum_ov006_0215a384_332 = 0x140 };
#else
enum { Enum_ov006_0215a384_12 = 0xc, Enum_ov006_0215a384_332 = 0x14c };
#endif

#include <Memory/SafeAllocator.h>
#include <Filesystem/BackgroundLoader.h>

struct ItemData_0208358c_2 {
    void* unknown_0_;
    char unknown_4_[0x1c];
};

struct Struct_ov006_02157a60_2;
struct Struct_02071d60;

struct Struct_ov006_02156f04 {
    ItemData_0208358c_2 unknown_0_;
    char unknown_20_[0x50];
    short itemId_70_;
};

struct Struct_ov006_021537d0 {
    short recipeId_0_;
    short resultItemId_2_;
    short unknown_4_[3];
    char unknown_a_[0xa];
    short alchemiracleRecipeId_14_;
};

struct Struct_ov006_0215ffda {
    short itemIds_0_[4];
};

struct Struct_ov006_02154614;

struct KrakPotMenu_ov006_02157a60 {
    char unknown_0_[Enum_ov006_0215a384_12];
    SafeAllocator* pAllocators_c_;
    Struct_ov006_02154614* unknown_10_;
    char unknown_14_[0x20];
    Struct_ov006_021537d0* pRecipe_34_;
    char unknown_38_[Enum_ov006_0215a384_332-Enum_ov006_0215a384_12-0x2c];
    char unknown_14c_[0x17c-Enum_ov006_0215a384_332];
    Struct_ov006_02156f04 unknown_17c_[4];
    char unknown_34c_[0x8];
    int loadTaskId_354_;
    char unknown_358_[0x20];
    short ingredientIds_378_[3];
};

extern "C" void func_ov006_02157c78(Struct_ov006_02157a60_2* arg0);
extern "C" void CopyItemData_020836e4(ItemData_0208358c_2* dst, ItemData_0208358c_2* src);
extern "C" Struct_ov006_021537d0* FindAlchemyRecipe_02071d60(Struct_02071d60* recipeList, int recipeId);
extern "C" void func_020deef4(int arg0, int arg1, int arg2, short* arg3, short arg4);
extern "C" void func_ov006_02156f04(Struct_ov006_02154614* arg0, Struct_ov006_02156f04* arg1);

extern "C" const Struct_ov006_0215ffda gInitialAlchemyItemIds_ov006_0215ffda;

// USA: FinishKrakPotItemDataLoad_ov006_0215a384
extern "C" ARM unsigned char FinishKrakPotItemDataLoad_ov006_0215a384(KrakPotMenu_ov006_02157a60* menu, int isAlchemiracle) {
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (backgroundLoader->GetTaskStatus(menu->loadTaskId_354_)) {
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(menu->loadTaskId_354_, &fileData, &fileSize);
        if (fileData != 0) {
            menu->pAllocators_c_[8].Reset();
            Struct_ov006_0215ffda itemIds = gInitialAlchemyItemIds_ov006_0215ffda;
            ItemData_0208358c_2 loadedItemData[4];
            unsigned char i;
            for (i = 0; i < 4; i++) {
                func_ov006_02157c78((Struct_ov006_02157a60_2*)&menu->unknown_17c_[i]);
                CopyItemData_020836e4(&loadedItemData[i], &menu->unknown_17c_[i].unknown_0_);
            }
            Struct_ov006_021537d0* recipe = menu->pRecipe_34_;
            if (recipe != 0) {
                if (isAlchemiracle)
                    recipe = FindAlchemyRecipe_02071d60((Struct_02071d60*)menu->unknown_14c_, recipe->alchemiracleRecipeId_14_);
                short resultItemId = recipe->resultItemId_2_;
                menu->unknown_17c_[0].itemId_70_ = resultItemId;
                itemIds.itemIds_0_[0] = resultItemId;
            }
            short firstIngredientId = menu->ingredientIds_378_[0];
            menu->unknown_17c_[1].itemId_70_ = firstIngredientId;
            itemIds.itemIds_0_[1] = firstIngredientId;
            short secondIngredientId = menu->ingredientIds_378_[1];
            menu->unknown_17c_[2].itemId_70_ = secondIngredientId;
            itemIds.itemIds_0_[2] = secondIngredientId;
            short thirdIngredientId = menu->ingredientIds_378_[2];
            menu->unknown_17c_[3].itemId_70_ = thirdIngredientId;
            itemIds.itemIds_0_[3] = thirdIngredientId;
            if (menu->pRecipe_34_ != 0) {
                if (itemIds.itemIds_0_[1] < 0) {
                    short recipeFirstIngredientId = menu->pRecipe_34_->unknown_4_[0];
                    menu->unknown_17c_[1].itemId_70_ = recipeFirstIngredientId;
                    itemIds.itemIds_0_[1] = recipeFirstIngredientId;
                }
                if (itemIds.itemIds_0_[2] < 0) {
                    short recipeSecondIngredientId = menu->pRecipe_34_->unknown_4_[1];
                    menu->unknown_17c_[2].itemId_70_ = recipeSecondIngredientId;
                    itemIds.itemIds_0_[2] = recipeSecondIngredientId;
                }
                if (itemIds.itemIds_0_[3] < 0) {
                    short recipeThirdIngredientId = menu->pRecipe_34_->unknown_4_[2];
                    menu->unknown_17c_[3].itemId_70_ = recipeThirdIngredientId;
                    itemIds.itemIds_0_[3] = recipeThirdIngredientId;
                }
            }
            func_020deef4((int)loadedItemData, (int)fileData, fileSize, itemIds.itemIds_0_, 4);
            if (itemIds.itemIds_0_[1] == itemIds.itemIds_0_[2] && itemIds.itemIds_0_[2] > 0)
                CopyItemData_020836e4(&loadedItemData[2], &loadedItemData[1]);
            if (itemIds.itemIds_0_[1] == itemIds.itemIds_0_[3] && itemIds.itemIds_0_[3] > 0)
                CopyItemData_020836e4(&loadedItemData[3], &loadedItemData[1]);
            if (itemIds.itemIds_0_[2] == itemIds.itemIds_0_[3] && itemIds.itemIds_0_[3] > 0)
                CopyItemData_020836e4(&loadedItemData[3], &loadedItemData[2]);
            for (i = 0; i < 4; i++)
                CopyItemData_020836e4(&menu->unknown_17c_[i].unknown_0_, &loadedItemData[i]);
            func_ov006_02156f04(menu->unknown_10_, menu->unknown_17c_);
        }
        backgroundLoader->RemoveTask(menu->loadTaskId_354_);
        menu->loadTaskId_354_ = -1;
    }
    if (menu->loadTaskId_354_ == -1)
        return 1;
    return 0;
}
