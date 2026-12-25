#include <globaldefs.h>

struct Struct_0209a104_2 {
    unsigned short unknown_0_;
    unsigned short actionId_2_;
    int unknown_4_;
    unsigned short fieldActionId_8_;
    unsigned short listOrder_a_;
};

extern "C" void CopySkillTableEntry_0209a530(struct Struct_0209a104_2* destination, struct Struct_0209a104_2* source);

struct Struct_0209a4f0 {
    struct Struct_0209a104_2* pEntries_0_;
    int count_4_;
};

// USA: AppendSkillTableEntry_0209a4f0
extern "C" ARM void AppendSkillTableEntry_0209a4f0(struct Struct_0209a4f0* table, struct Struct_0209a104_2* entry) {
    struct Struct_0209a104_2* entries;
    int count;
    entries = table->pEntries_0_;
    if (entries == NULL) return;
    count = table->count_4_;
    if (count >= 0x11f) return;
    table->count_4_ = count + 1;
    CopySkillTableEntry_0209a530(&table->pEntries_0_[count], entry);
}
