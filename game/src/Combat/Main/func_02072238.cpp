#include <globaldefs.h>

struct Struct_02072238 {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 21;
    unsigned int isInFilter_12_5_ : 1;
    unsigned int unknown_12_6_ : 10;
    short unknown_14_;
    short baseRecipeId_16_;
    short unknown_18_;
    short nameSortIndex_1a_;
};

struct Struct_020721f8_2 {
    char unknown_0_[4];
    struct Struct_02072238* pRecipes_4_;
    char unknown_8_[2];
    unsigned short entryCount_a_;
};

// USA: FindNextAlchemyRecipeByName_02072238
extern "C" ARM struct Struct_02072238* FindNextAlchemyRecipeByName_02072238(struct Struct_020721f8_2* recipeList, int previousSortIndex) {
    unsigned short entryCount = recipeList->entryCount_a_;
    struct Struct_02072238* recipes = recipeList->pRecipes_4_;
    struct Struct_02072238* nextRecipe = NULL;
    int nextSortIndex = 0x7fff;
    unsigned short i = 0;
    for (; i < entryCount; i++) {
        struct Struct_02072238* recipe = (struct Struct_02072238*)((char*)recipes + (i << 5));
        if (recipe->isInFilter_12_5_) {
            if (recipe->nameSortIndex_1a_ > previousSortIndex && nextSortIndex > recipe->nameSortIndex_1a_) {
                if (recipe->baseRecipeId_16_ <= 0) {
                    nextSortIndex = recipe->nameSortIndex_1a_;
                    nextRecipe = recipe;
                }
            }
        }
    }
    return nextRecipe;
}
