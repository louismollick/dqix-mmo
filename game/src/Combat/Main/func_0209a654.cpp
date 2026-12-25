#include <globaldefs.h>

struct Struct_0209a654 {
    char unknown_0_[12];
};
struct Struct_0209a654_2 {
    struct Struct_0209a654* pEntries_0_;
    int count_4_;
};

// USA: GetSkillTableEntry_0209a654
extern "C" ARM struct Struct_0209a654* GetSkillTableEntry_0209a654(struct Struct_0209a654_2* table, unsigned int index) {
    if (table->count_4_ <= index) {
        return NULL;
    }
    return &table->pEntries_0_[index];
}
