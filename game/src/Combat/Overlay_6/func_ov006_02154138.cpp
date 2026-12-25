#include <globaldefs.h>

extern "C" void* __clear(void*, int);
extern "C" int GetBattleRecords_020ac4c0(void*);
extern "C" int SetBattleRecords_020ac494(void*);

struct Struct_ov006_02154138 {
    short recipeId_0_;
    unsigned short isMade_2_0_ : 1;
    unsigned short unknown_2_1_ : 15;
};
struct Struct_ov006_02154138_2 {
    short recipeId_0_;
    char unknown_2_[0x14];
    short baseRecipeId_16_;
    char unknown_18_[8];
};
struct Struct_ov006_02154138_3 {
    char unknown_0_[4];
    Struct_ov006_02154138_2* pRecipes_4_;
    char unknown_8_[2];
    unsigned short entryCount_a_;
};
struct Struct_ov006_02154138_4 {
    Struct_ov006_02154138_3* pRecipeList_0_;
    char unknown_4_[0x1c];
    Struct_ov006_02154138* pRecipeStates_20_;
    unsigned short recipeStateCount_24_;
};
struct Struct_ov006_02154138_5 {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 23;
    unsigned int alchenomiconCount_12_7_ : 9;
    char unknown_14_[0x9c];
};

// USA: UpdateAlchenomiconCount_ov006_02154138
extern "C" ARM int UpdateAlchenomiconCount_ov006_02154138(void* recipeBook) {
    Struct_ov006_02154138_4* book = (Struct_ov006_02154138_4*)recipeBook;
    if (!book->pRecipeList_0_) return 0;
    signed char recipeFlags[472];
    Struct_ov006_02154138_5 battleRecords;
    unsigned short alchenomiconCount = 0;
    __clear(recipeFlags, sizeof(recipeFlags));
    for (unsigned short i = 0; i < book->recipeStateCount_24_; i++) {
        short recipeId = book->pRecipeStates_20_[i].recipeId_0_;
        recipeFlags[recipeId] |= book->pRecipeStates_20_[i].isMade_2_0_;
    }
    for (unsigned short i = 0; i < book->pRecipeList_0_->entryCount_a_; i++) {
        Struct_ov006_02154138_2* recipe = (Struct_ov006_02154138_2*)((unsigned int)book->pRecipeList_0_->pRecipes_4_ + (short)i * 0x20);
        if (recipe && recipe->baseRecipeId_16_ < 0) recipeFlags[recipe->recipeId_0_] |= 2;
    }
    for (unsigned short i = 1; i < 472; i++) {
        if (recipeFlags[i] == 3) alchenomiconCount++;
    }
    GetBattleRecords_020ac4c0(&battleRecords);
    battleRecords.alchenomiconCount_12_7_ = alchenomiconCount;
    SetBattleRecords_020ac494(&battleRecords);
    return (short)alchenomiconCount;
}
