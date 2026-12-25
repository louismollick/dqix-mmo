#include <globaldefs.h>

struct Struct_02071874 {
    short recipeId_0_;
    short resultItemId_2_;
    short firstIngredientId_4_;
    short secondIngredientId_6_;
    short thirdIngredientId_8_;
    unsigned short ingredientCountsAndChanceStat_a_;
    int chanceAndCategory_c_;
    int statBoundsFlagsAndSubcategory_10_;
    short variantRecipeId_14_;
    short baseRecipeId_16_;
    short typeSortIndex_18_;
    short nameSortIndex_1a_;
    int pNext_1c_;
};

struct Struct_02071cc8 {
    char unknown_0_[4];
    struct Struct_02071874* pRecipes_4_;
    unsigned short capacity_8_;
    unsigned short entryCount_a_;
};

// USA: AppendAlchemyRecipe_02071cc8
extern "C" ARM void AppendAlchemyRecipe_02071cc8(struct Struct_02071cc8* recipeList, struct Struct_02071874* recipe) {
    struct Struct_02071874* slot;
    if (recipeList->capacity_8_ <= recipeList->entryCount_a_) {
        return;
    }
    slot = &recipeList->pRecipes_4_[recipeList->entryCount_a_];
    slot->recipeId_0_ = recipe->recipeId_0_;
    slot->resultItemId_2_ = recipe->resultItemId_2_;
    slot->firstIngredientId_4_ = recipe->firstIngredientId_4_;
    slot->secondIngredientId_6_ = recipe->secondIngredientId_6_;
    slot->thirdIngredientId_8_ = recipe->thirdIngredientId_8_;
    slot->ingredientCountsAndChanceStat_a_ = recipe->ingredientCountsAndChanceStat_a_;
    slot->chanceAndCategory_c_ = recipe->chanceAndCategory_c_;
    slot->statBoundsFlagsAndSubcategory_10_ = recipe->statBoundsFlagsAndSubcategory_10_;
    slot->variantRecipeId_14_ = recipe->variantRecipeId_14_;
    slot->baseRecipeId_16_ = recipe->baseRecipeId_16_;
    slot->typeSortIndex_18_ = recipe->typeSortIndex_18_;
    slot->nameSortIndex_1a_ = recipe->nameSortIndex_1a_;
    slot->pNext_1c_ = recipe->pNext_1c_;
    recipeList->entryCount_a_++;
}
