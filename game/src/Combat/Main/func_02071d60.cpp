#include <globaldefs.h>

struct Struct_02071d60_2 {
    short recipeId_0_;
    char unknown_2_[0x1e];
};

struct Struct_02071d60 {
    void* unknown_0_;
    struct Struct_02071d60_2* pRecipes_4_;
    unsigned short unknown_8_;
    unsigned short entryCount_a_;
};

// USA: FindAlchemyRecipe_02071d60
extern "C" ARM struct Struct_02071d60_2* FindAlchemyRecipe_02071d60(struct Struct_02071d60* recipeList, int recipeId) {
    unsigned short i;
    for (i = 0; i < recipeList->entryCount_a_; i++) {
        if (recipeId == recipeList->pRecipes_4_[i].recipeId_0_) {
            return &recipeList->pRecipes_4_[i];
        }
    }
    return NULL;
}
