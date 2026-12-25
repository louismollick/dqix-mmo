#include <globaldefs.h>

struct Struct_02089fb0 {
    signed char id_0_;
    unsigned char unknown_1_[0x3f];
};

struct Struct_02086f24_5 {
    struct Struct_02089fb0* pEntries_0_;
    short count_4_;
};

// USA: FindPresetEntry_02089fb0
extern "C" ARM struct Struct_02089fb0* FindPresetEntry_02089fb0(struct Struct_02086f24_5* table, int id) {
    short i;
    if (id < 0) {
        return 0;
    }
    if (table->pEntries_0_ == 0) {
        return 0;
    }
    if (table->count_4_ == 0) {
        return 0;
    }
    for (i = 0; i < table->count_4_; i++) {
        signed char entryId = table->pEntries_0_[i].id_0_;
        if (entryId == id) {
            return &table->pEntries_0_[i];
        }
    }
    return 0;
}
