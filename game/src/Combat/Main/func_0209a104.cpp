#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_0209a104_3 {
    unsigned int skill_0_0_ : 5;
    unsigned int requiredPoints_0_5_ : 7;
    unsigned int bonus_1_4_ : 8;
    unsigned int unknown_2_4_ : 5;
    unsigned int unknown_3_1_ : 7;
};
union Struct_0209a104 { struct Struct_0209a104_3 unknown_0_; unsigned int unknown1_0_; unsigned int unknown2_0_; };
struct Struct_0209a104_2 {
    unsigned short id_0_0_ : 11;
    unsigned short effectType_1_3_ : 5;
    unsigned short actionId_2_;
    union Struct_0209a104 unknown_4_;
    unsigned short fieldActionId_8_;
    unsigned short listOrder_a_;
};

struct Struct_0209a4f0;
extern "C" void AppendSkillTableEntry_0209a4f0(struct Struct_0209a4f0* table, struct Struct_0209a104_2* entry);

extern struct Struct_0209a4f0* gLoadingSkillTable_02109ba4;

static inline int inline_0209a104(char* arg0, int arg1) { struct Struct_0201c1c8* var0 = (struct Struct_0201c1c8*)(arg0 + arg1); int var1 = ((Script::Parameter*)var0)->ToInt(); return var1; }

// USA: RunAppendSkillTableEntryCommand_0209a104
extern "C" ARM int RunAppendSkillTableEntryCommand_0209a104(char* params) {
    struct Struct_0209a104_2 entry;
    unsigned int var1;

    entry.id_0_0_ = inline_0209a104(params, 0);
    entry.unknown_4_.unknown_0_.skill_0_0_ = inline_0209a104(params, 8);
    entry.unknown_4_.unknown_0_.requiredPoints_0_5_ = inline_0209a104(params, 0x10);
    entry.actionId_2_ = inline_0209a104(params, 0x18);
    entry.effectType_1_3_ = inline_0209a104(params, 0x20);
    var1 = (unsigned int)inline_0209a104(params, 0x28); var1 <<= 24; entry.unknown_4_.unknown1_0_ &= ~0xff000u; entry.unknown_4_.unknown1_0_ |= var1 >> 12;
    entry.fieldActionId_8_ = inline_0209a104(params, 0x30);
    entry.listOrder_a_ = inline_0209a104(params, 0x38);
    var1 = (unsigned int)inline_0209a104(params, 0x40) << 27; entry.unknown_4_.unknown1_0_ &= ~0x1f00000u; entry.unknown_4_.unknown1_0_ |= var1 >> 7;
    entry.unknown_4_.unknown2_0_ = entry.unknown_4_.unknown1_0_ & 0x01ffffffu;

    AppendSkillTableEntry_0209a4f0(gLoadingSkillTable_02109ba4, &entry);
    return 1;
}
