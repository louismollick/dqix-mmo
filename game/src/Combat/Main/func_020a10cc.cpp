#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

struct Struct_020a14fc;
extern "C" void AllocateAccoladeTable_020a14fc(struct Struct_020a14fc* table, void* allocator, int capacity);

struct Struct_020a10cc {
    struct Struct_0201c1c8 unknown_0_;
    struct Struct_0201c1c8 unknown_8_;
    struct Struct_0201c1c8 unknown_10_;
    struct Struct_0201c1c8 unknown_18_;
};

struct Struct_02109d94 {
    unsigned char categoryMask_0_;
    char unknown_1_;
    unsigned short idFilterCount_2_;
    struct Struct_020a14fc* pTable_4_;
    void* pAllocator_8_;
    int pIdFilter_c_;
};
extern struct Struct_02109d94 data_02109d94;

// USA: RunAllocateAccoladeTableCommand_020a10cc
extern "C" ARM int RunAllocateAccoladeTableCommand_020a10cc(struct Struct_020a10cc* params) {
    unsigned short capacity = 0;
    unsigned short var1 = (unsigned short)((Script::Parameter*)&params->unknown_0_)->ToInt();
    unsigned short var2 = (unsigned short)((Script::Parameter*)&params->unknown_8_)->ToInt();
    unsigned short var3 = (unsigned short)((Script::Parameter*)&params->unknown_10_)->ToInt();
    unsigned short var4 = (unsigned short)((Script::Parameter*)&params->unknown_18_)->ToInt();

    if (data_02109d94.categoryMask_0_ & 1) capacity += var1;
    if (data_02109d94.categoryMask_0_ & 2) capacity += var2;
    if (data_02109d94.categoryMask_0_ & 4) capacity += var3;
    if (data_02109d94.categoryMask_0_ & 8) capacity += var4;

    if (data_02109d94.pIdFilter_c_ != 0 && data_02109d94.idFilterCount_2_ != 0) {
        capacity = data_02109d94.idFilterCount_2_;
    }

    AllocateAccoladeTable_020a14fc(data_02109d94.pTable_4_, data_02109d94.pAllocator_8_, capacity);
    return 1;
}
