#include <globaldefs.h>

struct Struct_020a1180 {
    unsigned int id_0_0_ : 9;   // bits 0-8
    unsigned int maleNameSortIndex_1_1_ : 9;   // bits 9-17
    unsigned int femaleNameSortIndex_2_2_ : 9;   // bits 18-26
    unsigned int category_3_3_ : 3;   // bits 27-29
    unsigned int plateType_3_6_ : 2;   // bits 30-31
    int pText_4_;   // 0x4
    int pNext_8_;   // 0x8
};

// USA: ClearAccoladeEntry_020a1380
extern "C" ARM void ClearAccoladeEntry_020a1380(struct Struct_020a1180* entry) {
    entry->id_0_0_ = 0;
    entry->maleNameSortIndex_1_1_ = 0;
    entry->femaleNameSortIndex_2_2_ = 0;
    entry->category_3_3_ = 0;
    entry->plateType_3_6_ = 0;
    entry->pText_4_ = 0;
    entry->pNext_8_ = 0;
}
