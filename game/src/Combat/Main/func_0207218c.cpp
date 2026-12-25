#include <globaldefs.h>

struct Struct_0207218c {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 21;
    unsigned int isInFilter_12_5_ : 1;
    unsigned int unknown_12_6_ : 10;
    short unknown_14_;
    short baseRecipeId_16_;
    short typeSortIndex_18_;
};

struct Struct_0207214c_2 {
    char unknown_0_[4];
    struct Struct_0207218c* pRecipes_4_;
    char unknown_8_[2];
    unsigned short entryCount_a_;
};

// USA: FindNextAlchemyRecipeByType_0207218c
extern "C" ARM struct Struct_0207218c* FindNextAlchemyRecipeByType_0207218c(struct Struct_0207214c_2* recipeList, int previousSortIndex) {
    unsigned short entryCount = recipeList->entryCount_a_;
    struct Struct_0207218c* recipes = recipeList->pRecipes_4_;
    struct Struct_0207218c* nextRecipe = NULL;
    int nextSortIndex = 0x7fff;
    unsigned short i = 0;
    for (; i < entryCount; i++) {
        struct Struct_0207218c* recipe = (struct Struct_0207218c*)((char*)recipes + (i << 5));
        if (recipe->isInFilter_12_5_) {
            if (recipe->typeSortIndex_18_ > previousSortIndex && nextSortIndex > recipe->typeSortIndex_18_) {
                if (recipe->baseRecipeId_16_ <= 0) {
                    nextSortIndex = recipe->typeSortIndex_18_;
                    nextRecipe = recipe;
                }
            }
        }
    }
    return nextRecipe;
}
