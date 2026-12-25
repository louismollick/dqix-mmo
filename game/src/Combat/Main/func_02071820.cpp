#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_02108d98 {
    unsigned short idFilterCount_0_;
    unsigned short unknown_2_;
    int unknown_4_;
    int allocator_8_;
    int unknown_c_;
};
extern struct Struct_02108d98 gAlchemyRecipeScriptContext_02108d98;

struct Struct_0201c1c8;
extern "C" void AllocateAlchemyRecipeList_02071c64(int recipeList, int allocator, int capacity);

// USA: RunAllocateAlchemyRecipeListCommand_02071820
extern "C" ARM int RunAllocateAlchemyRecipeListCommand_02071820(struct Struct_0201c1c8* params) {
    if (gAlchemyRecipeScriptContext_02108d98.unknown_4_ != 0 && gAlchemyRecipeScriptContext_02108d98.idFilterCount_0_ != 0) {
        AllocateAlchemyRecipeList_02071c64(gAlchemyRecipeScriptContext_02108d98.unknown_c_, gAlchemyRecipeScriptContext_02108d98.allocator_8_, gAlchemyRecipeScriptContext_02108d98.idFilterCount_0_);
    } else {
        AllocateAlchemyRecipeList_02071c64(gAlchemyRecipeScriptContext_02108d98.unknown_c_, gAlchemyRecipeScriptContext_02108d98.allocator_8_,
                      (unsigned short)((Script::Parameter*)params)->ToInt());
    }
    return 1;
}
