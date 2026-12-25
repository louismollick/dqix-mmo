#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_02013fb4;

struct Struct_0201f040 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    int unknown_20_;
    int unknown_24_;
    int unknown_28_;
    char unknown_2c_[0x400];
    unsigned char unknown_42c_;
};

struct Struct_02108d98_2 {
    unsigned short idFilterCount_0_;
    char unknown_2_[2];
    int pIdFilter_4_;
    int allocator_8_;
    int pRecipeList_c_;
};
extern struct Struct_02108d98_2 gAlchemyRecipeScriptContext_02108d98;

extern int data_020f0c78;

// USA: LoadAlchemyRecipeList_02071c00
extern "C" ARM void LoadAlchemyRecipeList_02071c00(int recipeList, int allocator, struct Struct_02013fb4* fileData, int fileSize) {
    struct Struct_0201f040 runner;

    gAlchemyRecipeScriptContext_02108d98.pRecipeList_c_ = recipeList;
    gAlchemyRecipeScriptContext_02108d98.allocator_8_ = allocator;
    gAlchemyRecipeScriptContext_02108d98.pIdFilter_4_ = 0;
    gAlchemyRecipeScriptContext_02108d98.idFilterCount_0_ = 0;

    ((Script*)&runner)->Initialize();
    ((Script*)&runner)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f0c78);
    ((Script*)&runner)->Load(fileData, fileSize);
    ((Script*)&runner)->Execute();
}
