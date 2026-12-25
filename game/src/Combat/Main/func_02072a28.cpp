#include <globaldefs.h>

struct Struct_0207267c {
    short id_0_;
    int pText_4_;
};

struct Struct_02072a28 {
    struct Struct_0207267c* pEntries_0_;
    short capacity_4_;
    short count_6_;
};

// USA: AppendStringListEntry_02072a28
extern "C" ARM void AppendStringListEntry_02072a28(struct Struct_02072a28* stringList, struct Struct_0207267c* entry) {
    struct Struct_0207267c* slot;
    if (stringList->capacity_4_ <= stringList->count_6_) {
        return;
    }
    slot = &stringList->pEntries_0_[stringList->count_6_];
    slot->id_0_ = entry->id_0_;
    slot->pText_4_ = entry->pText_4_;
    stringList->count_6_++;
}
