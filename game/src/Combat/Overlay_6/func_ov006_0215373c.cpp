#include <globaldefs.h>

// USA: SetKrakPotRecipeList_ov006_0215373c
extern "C" ARM void SetKrakPotRecipeList_ov006_0215373c(void* recipeLookup, int recipeList) {
    *(int*)((char*)recipeLookup + 0x0) = recipeList;
}
