#include <globaldefs.h>

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_0209ab7c_2 { unsigned short spellId_0_; unsigned short requiredLevel_2_; };
struct Struct_0209ab7c_5 {
    unsigned char unknown_0_[0xc];
    struct Struct_0209ab7c_2 listEntries_c_[17];
};
struct Struct_0209ab7c {
    unsigned char unknown_0_[0x100];
    struct Struct_0209ab7c_5 unknown_100_[13];
    unsigned char unknown_510_[0xc];
    int listEntryCounts_51c_[16];
};
struct Struct_0209ab7c_3 {
    struct Struct_0209ab7c* pBlock_0_;
};
struct Struct_0209ab7c_4 {
#if defined(jpn)
    unsigned char unknown_0_[0x8b8];
#else
    unsigned char unknown1_0_[0x950];
#endif
    int vocation_950_;
};

extern "C" int func_02053c6c(unsigned char* arg0);

// USA: CollectVocationSpellIds_0209ab7c
extern "C" ARM int CollectVocationSpellIds_0209ab7c(struct Struct_0209ab7c_3* table, unsigned char* partyMemberBase, unsigned char* spellIds,
                                 int arg3) {
    if (&table->pBlock_0_->unknown_100_[0].listEntries_c_[0] == NULL) return 0;
    if (&table->pBlock_0_->listEntryCounts_51c_[0] == NULL) return 0;
    struct Struct_0209ab7c_4* memberData = (struct Struct_0209ab7c_4*)func_02053c6c(partyMemberBase);
    if (memberData == 0) return 0;
    int vocation = memberData->vocation_950_;
    int i;
    unsigned short spellId;
    int spellCount = 0;
    for (i = 0; i < table->pBlock_0_->listEntryCounts_51c_[vocation]; i++) {
        int level = *(unsigned short*)((unsigned char*)memberData + memberData->vocation_950_ * 2 + 0x100 + 0x6c);
        int requiredLevel = table->pBlock_0_->unknown_100_[vocation].listEntries_c_[i].requiredLevel_2_;
        spellId = table->pBlock_0_->unknown_100_[vocation].listEntries_c_[i].spellId_0_;
        if (level >= requiredLevel) {
            spellIds[spellCount] = (unsigned char)spellId;
            spellCount++;
        }
    }
    return spellCount;
}
