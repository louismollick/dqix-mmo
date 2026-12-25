#include <globaldefs.h>

struct Struct_0209a77c_2 {
    unsigned short spellId_0_;
    unsigned short actionId_2_;
};
struct Struct_0209a93c_2 {
    struct Struct_0209a77c_2 entries_0_[0x42];
    int count_108_;
};
struct Struct_0209a93c {
    struct Struct_0209a93c_2* pBlock_0_;
};

// USA: AppendSpellTableEntry_0209a93c
extern "C" ARM void AppendSpellTableEntry_0209a93c(struct Struct_0209a93c* table, struct Struct_0209a77c_2* entry) {
    struct Struct_0209a93c_2* block = table->pBlock_0_;
    int count;
    if (block == NULL) {
        return;
    }
    count = block->count_108_;
    if (count >= 0x42) {
        return;
    }
    block->count_108_ = count + 1;
    {
        struct Struct_0209a77c_2* spellEntry = &table->pBlock_0_->entries_0_[count];
        spellEntry->spellId_0_ = entry->spellId_0_;
        spellEntry->actionId_2_ = entry->actionId_2_;
    }
}
