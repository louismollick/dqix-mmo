#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0209a218 { unsigned char unknown_0_[8]; };

struct Struct_0209a104_3 {
    unsigned int skill_0_0_ : 5;
    unsigned int requiredPoints_0_5_ : 7;
    unsigned int bonus_1_4_ : 8;
    unsigned int unknown_2_4_ : 5;
    unsigned int unknown_3_1_ : 7;
};
union Struct_0209a104 { struct Struct_0209a104_3 unknown_0_; unsigned int unknown1_0_; };
struct Struct_0209a104_2 {
    unsigned short id_0_0_ : 11;
    unsigned short effectType_1_3_ : 5;
    unsigned short actionId_2_;
    union Struct_0209a104 unknown_4_;
    unsigned short fieldActionId_8_;
    unsigned short listOrder_a_;
};

struct Struct_0209a55c;
extern "C" void AppendSkillBonusTableEntry_0209a55c(struct Struct_0209a55c* table, struct Struct_0209a104_2* entry);

extern struct Struct_0209a55c* gLoadingSkillTable_02109ba4;

static inline int inline_0209a218(const struct Struct_0209a218* arg0) { return ((Script::Parameter*)arg0)->ToInt(); }

// USA: RunAppendSkillBonusTableEntryCommand_0209a218
extern "C" ARM int RunAppendSkillBonusTableEntryCommand_0209a218(struct Struct_0209a218* params) {
    struct Struct_0209a104_2 entry;
    unsigned int var1;

    entry.id_0_0_ = inline_0209a218(&params[0]);
    entry.unknown_4_.unknown_0_.skill_0_0_ = inline_0209a218(&params[1]);
    entry.unknown_4_.unknown_0_.requiredPoints_0_5_ = inline_0209a218(&params[2]);
    entry.actionId_2_ = inline_0209a218(&params[3]);
    entry.effectType_1_3_ = inline_0209a218(&params[4]);
    var1 = inline_0209a218(&params[5]);
    entry.unknown_4_.unknown1_0_ &= ~0xff000u;
    entry.unknown_4_.unknown1_0_ |= (var1 & 0xff) << 12;
    entry.fieldActionId_8_ = inline_0209a218(&params[6]);
    entry.listOrder_a_ = inline_0209a218(&params[7]);
    var1 = inline_0209a218(&params[8]);
    entry.unknown_4_.unknown1_0_ &= ~0x1f00000u;
    entry.unknown_4_.unknown1_0_ |= (var1 & 0x1f) << 20;
    entry.unknown_4_.unknown_0_.unknown_3_1_ = 0;

    if (entry.unknown_4_.unknown_0_.bonus_1_4_ != 0) {
        AppendSkillBonusTableEntry_0209a55c(gLoadingSkillTable_02109ba4, &entry);
    }
    return 1;
}
