#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_02109d94_4 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_02109d94_4 data_02109d94;

struct Struct_020a14fc {
    void* pEntries_0_;              // 0x0
    unsigned short capacity_4_;  // 0x4
    unsigned short count_6_;      // 0x6
    char unknown_8_[4];               // 0x8
    void* pEntryBits_c_;               // 0xc
};

// USA: AllocateAccoladeTable_020a14fc
extern "C" ARM void AllocateAccoladeTable_020a14fc(struct Struct_020a14fc* table, void* allocator, int capacity) {
    int bitArraySize;
    if (allocator == NULL || capacity == 0) return;

    table->pEntries_0_ = data_02109d94.pAllocator_8_->Allocate(capacity * 0xc);
    table->capacity_4_ = (unsigned short)capacity;
    table->count_6_ = 0;

    bitArraySize = (table->capacity_4_ - 1) / 8 + 1;
    table->pEntryBits_c_ = data_02109d94.pAllocator_8_->Allocate(bitArraySize);
}
