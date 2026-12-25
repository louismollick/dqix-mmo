#include <globaldefs.h>

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_0209ac28_2 { unsigned short spellId_0_; unsigned short requiredLevel_2_; };
struct Struct_0209ac28_5 {
    unsigned char unknown_0_[0xc];
    struct Struct_0209ac28_2 listEntries_c_[17];
};
struct Struct_0209ac28 {
    unsigned char unknown_0_[0x100];
    struct Struct_0209ac28_5 unknown_100_[13];
    unsigned char unknown_510_[0xc];
    int listEntryCounts_51c_[16];
};
struct Struct_0209ac28_3 {
    struct Struct_0209ac28* pBlock_0_;
};
struct Struct_0209ac28_4 {
#if defined(jpn)
    unsigned char unknown_0_[0x8b8];
#else
    unsigned char unknown1_0_[0x950];
#endif
    int vocation_950_;
};

extern "C" int func_02053c6c(unsigned char* arg0);

// USA: IsSpellAvailableInVocation_0209ac28
extern "C" ARM int IsSpellAvailableInVocation_0209ac28(struct Struct_0209ac28_3* table, unsigned char* partyMemberBase, int spellId) {
    if (&table->pBlock_0_->unknown_100_[0].listEntries_c_[0] == NULL) return 0;
    if (&table->pBlock_0_->listEntryCounts_51c_[0] == NULL) return 0;
    struct Struct_0209ac28_4* memberData = (struct Struct_0209ac28_4*)func_02053c6c(partyMemberBase);
    if (memberData == 0) return 0;
    int vocation = memberData->vocation_950_ & 0xff;
    int level = *(unsigned short*)((unsigned char*)memberData + vocation * 2 + 0x100 + 0x6c) & 0xff;
    int i;
    for (i = 0; i < table->pBlock_0_->listEntryCounts_51c_[vocation]; i++) {
        if (table->pBlock_0_->unknown_100_[vocation].listEntries_c_[i].spellId_0_ == spellId) {
            return table->pBlock_0_->unknown_100_[vocation].listEntries_c_[i].requiredLevel_2_ <= level;
        }
    }
    return 0;
}
