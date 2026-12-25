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

extern int data_020f0cc8;

struct Struct_02108db0_4 {
    unsigned char skippedStringCount_0_;
    char unknown_1_;
    unsigned short idFilterCount_2_;
    void* pDestination_4_;
    void* pIdFilter_8_;
    int allocator_c_;
    void* pStringList_10_;
};
extern struct Struct_02108db0_4 data_02108db0;

// USA: LoadStringById_02072928
extern "C" ARM void LoadStringById_02072928(void* stringList, struct Struct_02013fb4* scriptData, int scriptSize, int stringId, void* destination, unsigned char skippedStringCount) {
    data_02108db0.pStringList_10_ = stringList;
    data_02108db0.allocator_c_ = 0;
    data_02108db0.pIdFilter_8_ = &stringId;
    data_02108db0.idFilterCount_2_ = 1;
    data_02108db0.pDestination_4_ = destination;
    data_02108db0.skippedStringCount_0_ = skippedStringCount;

    struct Struct_0201f040 script;
    ((Script*)&script)->Initialize();
    ((Script*)&script)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f0cc8);
    ((Script*)((struct Struct_0201f040_2*)&script))->Load(scriptData, scriptSize);
    ((Script*)((struct Struct_0201f040_3*)&script))->Execute();
}
