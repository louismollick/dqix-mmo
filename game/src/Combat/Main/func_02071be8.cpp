#include <globaldefs.h>

struct Struct_02071be8 {
    void* pFirstRecipe_0_;
    void* pRecipes_4_;
    unsigned short capacity_8_;
    unsigned short entryCount_a_;
};

// USA: ResetAlchemyRecipeList_02071be8
extern "C" ARM void ResetAlchemyRecipeList_02071be8(struct Struct_02071be8* recipeList) {
    recipeList->pFirstRecipe_0_ = NULL;
    recipeList->pRecipes_4_ = NULL;
    recipeList->capacity_8_ = 0;
    recipeList->entryCount_a_ = 0;
}
