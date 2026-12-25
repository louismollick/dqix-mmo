#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

extern "C" void AllocateStringListEntries_020729b4(int stringList, int allocator, int capacity);

struct Struct_02108db0 {
    unsigned short unknown_0_;
    unsigned short idFilterCount_2_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
};

extern struct Struct_02108db0 data_02108db0;

// USA: RunAllocateStringListEntriesCommand_02072628
extern "C" ARM int RunAllocateStringListEntriesCommand_02072628(struct Struct_0201c1c8* params) {
    unsigned short capacity = (unsigned short)((Script::Parameter*)params)->ToInt();
    if (data_02108db0.unknown_4_ != 0) return 1;
    if (data_02108db0.unknown_8_ != 0 && data_02108db0.idFilterCount_2_ != 0) capacity = data_02108db0.idFilterCount_2_;
    AllocateStringListEntries_020729b4(data_02108db0.unknown_10_, data_02108db0.unknown_c_, capacity);
    return 1;
}
