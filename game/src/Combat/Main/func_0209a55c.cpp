#include <globaldefs.h>

struct Struct_0209a104_2 {
    unsigned short unknown_0_;
    unsigned short actionId_2_;
    int unknown_4_;
    unsigned short fieldActionId_8_;
    unsigned short listOrder_a_;
};

extern "C" void CopySkillTableEntry_0209a530(struct Struct_0209a104_2* destination, struct Struct_0209a104_2* source);

struct Struct_0209a55c {
    struct Struct_0209a104_2* pEntries_0_;
    int count_4_;
};

// USA: AppendSkillBonusTableEntry_0209a55c
extern "C" ARM void AppendSkillBonusTableEntry_0209a55c(struct Struct_0209a55c* table, struct Struct_0209a104_2* entry) {
    struct Struct_0209a104_2* entries;
    int count;
    entries = table->pEntries_0_;
    if (entries == NULL) return;
    count = table->count_4_;
    if (count >= 0x74) return;
    table->count_4_ = count + 1;
    CopySkillTableEntry_0209a530(&table->pEntries_0_[count], entry);
}
