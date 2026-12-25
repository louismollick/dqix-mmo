#include <globaldefs.h>
#include "Resource/Script.h"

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

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

struct Struct_02109d94_3 {
    unsigned char categoryMask_0_;
    char unknown_1_;
    unsigned short idFilterCount_2_;
    void* pTable_4_;
    void* pAllocator_8_;
    int pIdFilter_c_;
};
extern struct Struct_02109d94_3 data_02109d94;

extern int data_020f18ec;

// USA: RunAccoladeTableScript_020a147c
extern "C" ARM void RunAccoladeTableScript_020a147c(void* table, void* allocator, struct Struct_02013fb4* scriptData, int scriptSize, int idFilter, unsigned short idFilterCount, unsigned char categoryMask) {
    if (allocator != 0 && scriptData != 0 && scriptSize != 0) {
        struct Struct_0201f040 script;
        data_02109d94.pTable_4_ = table;
        data_02109d94.pAllocator_8_ = allocator;
        data_02109d94.pIdFilter_c_ = idFilter;
        data_02109d94.idFilterCount_2_ = idFilterCount;
        data_02109d94.categoryMask_0_ = categoryMask;
        ((Script*)&script)->Initialize();
        ((Script*)&script)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f18ec);
        ((Script*)((struct Struct_0201f040_2*)&script))->Load(scriptData, scriptSize);
        ((Script*)((struct Struct_0201f040_3*)&script))->Execute();
    }
}
