#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 {
    int unknown_0_;
    int unknown_4_;
};

struct Struct_02071cc8;
struct Struct_02071874;
extern "C" void AppendAlchemyRecipe_02071cc8(struct Struct_02071cc8*, struct Struct_02071874*);

struct Struct_02071874_2 {
    unsigned int minChance_0_0_ : 10;
    unsigned int maxChance_1_2_ : 10;
    unsigned int category_2_4_ : 8;
    unsigned int unknown_3_4_ : 4;
};

struct Struct_02071874_3 {
    unsigned int statAtMinChance_0_0_ : 10;
    unsigned int statAtMaxChance_1_2_ : 10;
    unsigned int unknown_2_4_ : 1;
    unsigned int isInFilter_2_5_ : 1;
    unsigned int isMadeOrKnown_2_6_ : 1;
    unsigned int subcategory_2_7_ : 8;
    unsigned int unknown_3_7_ : 1;
};

struct Struct_02071874_4 {
    unsigned short firstIngredientCount_0_0_ : 4;
    unsigned short secondIngredientCount_0_4_ : 4;
    unsigned short thirdIngredientCount_1_0_ : 4;
    unsigned short chanceStat_1_4_ : 4;
};

struct Struct_02071874_5 {
    short recipeId_0_;
    short resultItemId_2_;
    short firstIngredientId_4_;
    short secondIngredientId_6_;
    short thirdIngredientId_8_;
    Struct_02071874_4 unknown_a_;
    Struct_02071874_2 chanceAndCategory_c_;
    Struct_02071874_3 statBoundsFlagsAndSubcategory_10_;
    short variantRecipeId_14_;
    short baseRecipeId_16_;
    short typeSortIndex_18_;
    short nameSortIndex_1a_;
    int pNext_1c_;
};
extern "C" void InitAlchemyRecipe_02071b38(struct Struct_02071874_5* recipe);

struct Struct_02108d98 {
    unsigned short idFilterCount_0_;
    unsigned short unknown_2_;
    short* unknown_4_;
    int allocator_8_;
    struct Struct_02071cc8* unknown_c_;
};
extern struct Struct_02108d98 gAlchemyRecipeScriptContext_02108d98;

// USA: func_02071874
extern "C" ARM int func_02071874(struct Struct_0201c1c8* arg0) {
    struct Struct_02071874_5 var0;
    short var1 = (short)((Script::Parameter*)(arg0++))->ToInt();

    if (gAlchemyRecipeScriptContext_02108d98.unknown_4_ != 0) {
        int var2 = 0;
        unsigned short var3;
        for (var3 = 0; var3 < gAlchemyRecipeScriptContext_02108d98.idFilterCount_0_; var3++) {
            if (gAlchemyRecipeScriptContext_02108d98.unknown_4_[var3] == var1) {
                var2 = 1;
                break;
            }
        }
        if (!var2) {
            return 1;
        }
    }

    InitAlchemyRecipe_02071b38(&var0);
    var0.recipeId_0_ = var1;
    var0.resultItemId_2_ = (short)((Script::Parameter*)(arg0++))->ToInt();
    if (arg0->unknown_0_ != 0) {
        var0.firstIngredientId_4_ = (short)((Script::Parameter*)(arg0++))->ToInt();
    } else {
        var0.firstIngredientId_4_ = 0;
        arg0++;
    }
    var0.unknown_a_.firstIngredientCount_0_0_ = (unsigned short)((Script::Parameter*)(arg0++))->ToInt();
    if (arg0->unknown_0_ != 0) {
        var0.secondIngredientId_6_ = (short)((Script::Parameter*)(arg0++))->ToInt();
    } else {
        var0.secondIngredientId_6_ = 0;
        arg0++;
    }
    var0.unknown_a_.secondIngredientCount_0_4_ = (unsigned short)((Script::Parameter*)(arg0++))->ToInt();
    if (arg0->unknown_0_ != 0) {
        var0.thirdIngredientId_8_ = (short)((Script::Parameter*)(arg0++))->ToInt();
    } else {
        var0.thirdIngredientId_8_ = 0;
        arg0++;
    }
    var0.unknown_a_.thirdIngredientCount_1_0_ = (unsigned short)((Script::Parameter*)(arg0++))->ToInt();
    var0.unknown_a_.chanceStat_1_4_ = (unsigned short)((Script::Parameter*)(arg0++))->ToInt();
    var0.chanceAndCategory_c_.minChance_0_0_ = ((Script::Parameter*)(arg0++))->ToInt();
    var0.chanceAndCategory_c_.maxChance_1_2_ = ((Script::Parameter*)(arg0++))->ToInt();
    var0.statBoundsFlagsAndSubcategory_10_.statAtMinChance_0_0_ = ((Script::Parameter*)(arg0++))->ToInt();
    var0.statBoundsFlagsAndSubcategory_10_.statAtMaxChance_1_2_ = ((Script::Parameter*)(arg0++))->ToInt();
    var0.statBoundsFlagsAndSubcategory_10_.unknown_2_4_ = ((Script::Parameter*)(arg0++))->ToInt();
    var0.chanceAndCategory_c_.category_2_4_ = ((Script::Parameter*)(arg0++))->ToInt();
    var0.statBoundsFlagsAndSubcategory_10_.subcategory_2_7_ = ((Script::Parameter*)(arg0++))->ToInt();
    var0.variantRecipeId_14_ = (short)((Script::Parameter*)(arg0++))->ToInt();
    var0.baseRecipeId_16_ = (short)((Script::Parameter*)(arg0++))->ToInt();
    var0.typeSortIndex_18_ = (short)((Script::Parameter*)(arg0++))->ToInt();
    var0.nameSortIndex_1a_ = (short)((Script::Parameter*)(arg0++))->ToInt();

    AppendAlchemyRecipe_02071cc8(gAlchemyRecipeScriptContext_02108d98.unknown_c_, (struct Struct_02071874*)&var0);
    return 1;
}
