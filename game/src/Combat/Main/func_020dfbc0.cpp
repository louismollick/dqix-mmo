#include <globaldefs.h>

struct Struct_020df850_4 {
    unsigned short groupCount_0_;
    unsigned short entryCount_2_;
};

// USA: GetGroupAndEntryDataSize_020dfbc0
extern "C" ARM int GetGroupAndEntryDataSize_020dfbc0(struct Struct_020df850_4* table) {
    return (int)((char*)(table->groupCount_0_ << 3) + (table->entryCount_2_ << 3));
}
