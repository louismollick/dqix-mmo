#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"

struct Struct_ov006_02153cbc {
    short recipeId_0_;
    unsigned short isMade_2_0_ : 1;
    unsigned short isKnown_2_1_ : 1;
    unsigned short unknown_2_2_ : 14;
};
struct Struct_ov006_02153cbc_2 {
    char unknown_0_[0x10];
    unsigned int statBoundsFlagsAndSubcategory_10_;
};
struct Struct_ov006_02153cbc_3 {
    char unknown_0_[0x68];
    char unknown_68_[0x48];
};
extern "C" {
void func_ov006_02153e54(Struct_ov006_02153cbc*);
void func_ov006_02153e8c(void*, Struct_ov006_02153cbc*);
int UpdateAlchenomiconCount_ov006_02154138(void*);
bool GetAlchemyRecipeStates_020ac2d4(int, short*, Struct_ov006_02153cbc*, int);
void SetAlchemyRecipeStates_020ac104(void*, Struct_ov006_02153cbc*, int);
Struct_ov006_02153cbc_2* FindAlchemyRecipe_02071d60(void*, short);
bool GetAlchemyCount_020ac0b4(unsigned int*);
void SetAlchemyCount_020ac08c(unsigned int*);
int GetBattleRecords_020ac4c0(void*);
void func_020a0228(void*, int);
int SetBattleRecords_020ac494(void*);
}
extern "C" ARM void RecordAlchemyRecipeMade_ov006_02153cbc(void* recipeBook, short madeRecipeId, short baseRecipeId, void* recipeList)
{
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    Struct_ov006_02153cbc recipeState;
    func_ov006_02153e54(&recipeState);
    if (GetAlchemyRecipeStates_020ac2d4(0, &madeRecipeId, &recipeState, 1)) {
        recipeState.isMade_2_0_ = 1;
        recipeState.isKnown_2_1_ = 1;
        SetAlchemyRecipeStates_020ac104(g_fileScratchSpace, &recipeState, 1);
        func_ov006_02153e8c(recipeBook, &recipeState);
        if (recipeList) {
            Struct_ov006_02153cbc_2* madeRecipe = FindAlchemyRecipe_02071d60(recipeList, madeRecipeId);
            if (madeRecipe) madeRecipe->statBoundsFlagsAndSubcategory_10_ |= 0x400000;
        }
    }
    if (baseRecipeId > 0) {
        func_ov006_02153e54(&recipeState);
        if (GetAlchemyRecipeStates_020ac2d4(0, &baseRecipeId, &recipeState, 1)) {
            recipeState.recipeId_0_ = baseRecipeId;
            recipeState.isKnown_2_1_ = 1;
            SetAlchemyRecipeStates_020ac104(g_fileScratchSpace, &recipeState, 1);
            func_ov006_02153e8c(recipeBook, &recipeState);
            if (recipeList) {
                Struct_ov006_02153cbc_2* baseRecipe = FindAlchemyRecipe_02071d60(recipeList, baseRecipeId);
                if (baseRecipe) baseRecipe->statBoundsFlagsAndSubcategory_10_ |= 0x400000;
            }
            UpdateAlchenomiconCount_ov006_02154138(recipeBook);
        }
    }
    unsigned int alchemyCount = 0;
    if (GetAlchemyCount_020ac0b4(&alchemyCount)) {
        alchemyCount++;
        if (alchemyCount > 99999) alchemyCount = 99999;
        SetAlchemyCount_020ac08c(&alchemyCount);
        Struct_ov006_02153cbc_3 battleRecords;
        GetBattleRecords_020ac4c0(&battleRecords);
        func_020a0228(battleRecords.unknown_68_, 1);
        SetBattleRecords_020ac494(&battleRecords);
    }
    BackgroundLoader::RemoveLockGlobal();
}
