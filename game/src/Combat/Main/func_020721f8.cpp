#include <globaldefs.h>
extern "C" struct Struct_020721f8* FindNextAlchemyRecipeByName_02072238(struct Struct_020721f8_2*, int);

struct Struct_020721f8 {
    unsigned char unknown_0_[0x1a];
    short nameSortIndex_1a_;
    struct Struct_020721f8* pNext_1c_;
};

struct Struct_02071ffc_3 {
    struct Struct_020721f8* pFirstRecipe_0_;
};

// USA: SortAlchemyRecipeListByName_020721f8
extern "C" ARM void SortAlchemyRecipeListByName_020721f8(struct Struct_02071ffc_3* recipeList) {
    struct Struct_020721f8* recipe;
    recipeList->pFirstRecipe_0_ = FindNextAlchemyRecipeByName_02072238((struct Struct_020721f8_2*)(recipeList), (int)(-1));
    if (recipeList->pFirstRecipe_0_ == NULL) return;
    recipe = recipeList->pFirstRecipe_0_;
    while (recipe != NULL) {
        struct Struct_020721f8* nextRecipe = FindNextAlchemyRecipeByName_02072238((struct Struct_020721f8_2*)(recipeList), (int)(recipe->nameSortIndex_1a_));
        recipe->pNext_1c_ = nextRecipe;
        recipe = nextRecipe;
    }
}
