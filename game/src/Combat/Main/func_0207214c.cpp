#include <globaldefs.h>
extern "C" struct Struct_0207214c* FindNextAlchemyRecipeByType_0207218c(struct Struct_0207214c_2*, int);

struct Struct_0207214c {
    unsigned char unknown_0_[0x18];
    short typeSortIndex_18_;
    unsigned char unknown_1a_[2];
    struct Struct_0207214c* pNext_1c_;
};

struct Struct_02071ffc_2 {
    struct Struct_0207214c* pFirstRecipe_0_;
};

// USA: SortAlchemyRecipeListByType_0207214c
extern "C" ARM void SortAlchemyRecipeListByType_0207214c(struct Struct_02071ffc_2* recipeList) {
    struct Struct_0207214c* recipe;
    recipeList->pFirstRecipe_0_ = FindNextAlchemyRecipeByType_0207218c((struct Struct_0207214c_2*)(recipeList), (int)(-1));
    if (recipeList->pFirstRecipe_0_ == NULL) return;
    recipe = recipeList->pFirstRecipe_0_;
    while (recipe != NULL) {
        struct Struct_0207214c* nextRecipe = FindNextAlchemyRecipeByType_0207218c((struct Struct_0207214c_2*)(recipeList), (int)(recipe->typeSortIndex_18_));
        recipe->pNext_1c_ = nextRecipe;
        recipe = nextRecipe;
    }
}
