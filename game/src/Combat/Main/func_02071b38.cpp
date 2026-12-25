#include <globaldefs.h>

struct Struct_02071874_2 {
    unsigned int minChance_0_0_ : 10;
    unsigned int maxChance_1_2_ : 10;
    unsigned int category_2_4_ : 8;
    unsigned int unknown_3_4_ : 4;
};

struct Struct_02071874_3 {
    unsigned int statAtMinChance_0_0_ : 10;
    unsigned int statAtMaxChance_1_2_ : 10;
    unsigned int unknown_2_4_ : 1;
    unsigned int isInFilter_2_5_ : 1;
    unsigned int isMadeOrKnown_2_6_ : 1;
    unsigned int subcategory_2_7_ : 8;
    unsigned int unknown_3_7_ : 1;
};

struct Struct_02071874_5 {
    short recipeId_0_;
    short resultItemId_2_;
    short firstIngredientId_4_;
    short secondIngredientId_6_;
    short thirdIngredientId_8_;
    unsigned short unknown_a_;
    Struct_02071874_2 chanceAndCategory_c_;
    Struct_02071874_3 statBoundsFlagsAndSubcategory_10_;
    short variantRecipeId_14_;
    short baseRecipeId_16_;
    short typeSortIndex_18_;
    short nameSortIndex_1a_;
    int pNext_1c_;
};

// USA: InitAlchemyRecipe_02071b38
extern "C" ARM void InitAlchemyRecipe_02071b38(Struct_02071874_5* recipe) {
    recipe->recipeId_0_ = -1;
    recipe->resultItemId_2_ = -1;
    recipe->firstIngredientId_4_ = -1;
    recipe->secondIngredientId_6_ = -1;
    recipe->thirdIngredientId_8_ = -1;
    unsigned short* ingredientCountsAndChanceStat = &recipe->unknown_a_;
    *ingredientCountsAndChanceStat &= ~0xf;
    *ingredientCountsAndChanceStat &= ~0xf0;
    *ingredientCountsAndChanceStat &= ~0xf00;
    *ingredientCountsAndChanceStat = (*ingredientCountsAndChanceStat & ~0xf000) | 0x1000;
    recipe->chanceAndCategory_c_.minChance_0_0_ = 0;
    recipe->chanceAndCategory_c_.maxChance_1_2_ = 0;
    recipe->chanceAndCategory_c_.category_2_4_ = 0;
    recipe->statBoundsFlagsAndSubcategory_10_.statAtMinChance_0_0_ = 0;
    recipe->statBoundsFlagsAndSubcategory_10_.statAtMaxChance_1_2_ = 0;
    recipe->statBoundsFlagsAndSubcategory_10_.unknown_2_4_ = 1;
    recipe->statBoundsFlagsAndSubcategory_10_.isInFilter_2_5_ = 0;
    recipe->statBoundsFlagsAndSubcategory_10_.isMadeOrKnown_2_6_ = 0;
    recipe->statBoundsFlagsAndSubcategory_10_.subcategory_2_7_ = 0;
    recipe->variantRecipeId_14_ = -1;
    recipe->baseRecipeId_16_ = -1;
    recipe->typeSortIndex_18_ = -1;
    recipe->nameSortIndex_1a_ = -1;
    recipe->pNext_1c_ = 0;
}
