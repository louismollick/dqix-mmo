#include <globaldefs.h>

struct Struct_020a1180_2 {
    unsigned int unknown_0_;
    unsigned int pText_4_;
    unsigned int unknown_8_;
};

struct Struct_020a1568 {
    struct Struct_020a1180_2* pEntries_0_;
    unsigned short capacity_4_;
    unsigned short count_6_;
};

// USA: AppendAccoladeEntry_020a1568
extern "C" ARM void AppendAccoladeEntry_020a1568(struct Struct_020a1568* table, struct Struct_020a1180_2* entry) {
    unsigned short count;
    struct Struct_020a1180_2* slot;
    if (entry == NULL) {
        return;
    }
    count = table->count_6_;
    if (table->capacity_4_ <= count) {
        return;
    }
    slot = &table->pEntries_0_[count];
    slot->unknown_0_ = entry->unknown_0_;
    slot->pText_4_ = entry->pText_4_;
    slot->unknown_8_ = entry->unknown_8_;
    table->count_6_++;
}
