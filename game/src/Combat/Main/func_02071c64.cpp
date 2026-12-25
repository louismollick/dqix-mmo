#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_02071c64 {
    void* pFirstRecipe_0_;
    void* pRecipes_4_;
    unsigned short capacity_8_;
    unsigned short entryCount_a_;
};

extern "C" void InitAlchemyRecipe_02071b38(void* recipe);

// USA: AllocateAlchemyRecipeList_02071c64
extern "C" ARM void AllocateAlchemyRecipeList_02071c64(struct Struct_02071c64* recipeList, void* allocator, unsigned int capacity) {
    if (recipeList->pRecipes_4_ != 0) return;
    recipeList->entryCount_a_ = 0;
    recipeList->capacity_8_ = capacity;
    void* recipes = ((SafeAllocator*)allocator)->Allocate(capacity << 5);
    recipeList->pRecipes_4_ = recipes;
    recipeList->pFirstRecipe_0_ = recipes;
    unsigned short i;
    for (i = 0; i < capacity; i++) {
        InitAlchemyRecipe_02071b38((char*)recipeList->pRecipes_4_ + i * 0x20);
    }
}
