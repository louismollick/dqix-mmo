#include <globaldefs.h>

struct Struct_0209aa40_2 {
    char unknown_0_[0x108];
    int count_108_;
};
struct Struct_0209aa40 {
    struct Struct_0209aa40_2* pBlock_0_;
};

// USA: GetSpellTableEntryCount_0209aa40
extern "C" ARM int GetSpellTableEntryCount_0209aa40(struct Struct_0209aa40* table) {
    struct Struct_0209aa40_2* block = table->pBlock_0_;
    if (block != NULL) {
        return block->count_108_;
    }
    return 0;
}
