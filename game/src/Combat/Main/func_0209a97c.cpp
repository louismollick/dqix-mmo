#include <globaldefs.h>

struct Struct_0209a7bc { unsigned short spellId_0_; unsigned short requiredLevel_2_; };
struct Struct_0209a97c_3 { struct Struct_0209a7bc unknown_0_[20]; };
struct Struct_0209a97c_2 {
    unsigned char unknown_0_[0x10c];
    struct Struct_0209a97c_3 listEntries_10c_[13];
    int listEntryCounts_51c_[16];
};
struct Struct_0209a97c {
    struct Struct_0209a97c_2* unknown_0_;
};

// USA: AppendSpellTableListEntry_0209a97c
extern "C" ARM void AppendSpellTableListEntry_0209a97c(struct Struct_0209a97c* table, int listIndex, struct Struct_0209a7bc* entry) {
    struct Struct_0209a97c_2* block = table->unknown_0_;
    int count;
    if (block == NULL) return;
    count = block->listEntryCounts_51c_[listIndex];
    if (count >= 0x14) return;
    block->listEntryCounts_51c_[listIndex]++;
    {
        struct Struct_0209a7bc* listEntry = &table->unknown_0_->listEntries_10c_[listIndex].unknown_0_[count];
        listEntry->spellId_0_ = entry->spellId_0_;
        listEntry->requiredLevel_2_ = entry->requiredLevel_2_;
    }
}
