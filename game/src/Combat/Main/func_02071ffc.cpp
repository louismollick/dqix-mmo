#include <globaldefs.h>

struct Struct_02071ffc_2;
struct Struct_02071ffc_3;
struct Struct_02071ffc_5;

extern "C" void SortAlchemyRecipeListByType_0207214c(struct Struct_02071ffc_2* recipeList);
extern "C" void SortAlchemyRecipeListByName_020721f8(struct Struct_02071ffc_3* recipeList);
extern "C" void func_020722a4(struct Struct_02071ffc_5** arg0, int arg1);

struct Struct_02071ffc {
    unsigned char unknown_0_[0xc];
    unsigned int unknown_c_0_ : 20;
    unsigned int category_e_4_   : 8;
    unsigned int unknown_f_4_ : 4;
    unsigned int unknown_10_0_ : 21;
    unsigned int isInFilter_12_5_   : 1;
    unsigned int unknown_12_6_: 1;
    unsigned int subcategory_12_7_  : 8;
    unsigned int unknown_13_7_ : 1;
    unsigned char unknown_14_[8];
    struct Struct_02071ffc* pNext_1c_;
};

struct Struct_02071ffc_4 {
    struct Struct_02071ffc* pFirstRecipe_0_;
    struct Struct_02071ffc* pRecipes_4_;
    unsigned char unknown_8_[2];
    unsigned short entryCount_a_;
};

// USA: FilterAndSortAlchemyRecipeList_02071ffc
extern "C" ARM struct Struct_02071ffc* FilterAndSortAlchemyRecipeList_02071ffc(struct Struct_02071ffc_4* recipeList, int categoryFilter, int subcategoryFilter, int sortOrder, short pageSize, short* recipeCount) {
    unsigned short entryCount = recipeList->entryCount_a_;
    struct Struct_02071ffc* recipes = recipeList->pRecipes_4_;
    unsigned short i, j, k;
    struct Struct_02071ffc* countedRecipe;

    recipeList->pFirstRecipe_0_ = NULL;
    for (i = 0; i < entryCount; i++) {
        struct Struct_02071ffc* resetRecipe = (struct Struct_02071ffc*)((char*)recipes + (i << 5));
        resetRecipe->pNext_1c_ = NULL;
        resetRecipe->isInFilter_12_5_ = 1;
    }
    if (categoryFilter >= 0) {
        for (j = 0; j < entryCount; j++) {
            struct Struct_02071ffc* categoryRecipe = (struct Struct_02071ffc*)((char*)recipes + (j << 5));
            categoryRecipe->isInFilter_12_5_ = (categoryRecipe->category_e_4_ == (unsigned int)categoryFilter);
        }
    }
    if (subcategoryFilter >= 0) {
        for (k = 0; k < entryCount; k++) {
            struct Struct_02071ffc* subcategoryRecipe = (struct Struct_02071ffc*)((char*)recipes + (k << 5));
            subcategoryRecipe->isInFilter_12_5_ = (subcategoryRecipe->subcategory_12_7_ == (unsigned int)subcategoryFilter);
        }
    }
    if (sortOrder == 0) {
        SortAlchemyRecipeListByType_0207214c((struct Struct_02071ffc_2*)recipeList);
    } else {
        SortAlchemyRecipeListByName_020721f8((struct Struct_02071ffc_3*)recipeList);
    }

    *recipeCount = 0;
    countedRecipe = recipeList->pFirstRecipe_0_;
    while (countedRecipe != NULL) {
        (*recipeCount)++;
        countedRecipe = countedRecipe->pNext_1c_;
    }

    func_020722a4((struct Struct_02071ffc_5**)recipeList, pageSize);
    return recipeList->pFirstRecipe_0_;
}
