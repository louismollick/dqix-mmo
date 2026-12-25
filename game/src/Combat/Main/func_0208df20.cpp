#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

struct Struct_02108fd4 {
    void* unknown_0_;
    int unknown_4_;
    void* pSkillEntries_8_;
    void* pAllocator_c_;
};
extern struct Struct_02108fd4 data_02108fd4;
extern int gSkillNameScriptOpcodes_020f1258;

struct Struct_0208df20 { int pFirstEntry_0_; short count_4_; };

// USA: LoadSkillEntryList_0208df20
extern "C" ARM void LoadSkillEntryList_0208df20(struct Struct_0208df20* skillEntries, void* allocator, int skillNameFile, int skillNameFileSize, int skills, void* skillCount) {
    char script[0x430];
    skillEntries->pFirstEntry_0_ = 0;
    skillEntries->count_4_ = 0;
    data_02108fd4.pAllocator_c_ = allocator;
    data_02108fd4.unknown_4_ = skills;
    data_02108fd4.unknown_0_ = &skillCount;
    data_02108fd4.pSkillEntries_8_ = skillEntries;
    ((Script*)((struct Struct_0201f040*)script))->Initialize();
    ((Script*)((struct Struct_0201f040*)script))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&gSkillNameScriptOpcodes_020f1258);
    ((Script*)((struct Struct_0201f040_2*)script))->Load((struct Struct_02013fb4*)skillNameFile, skillNameFileSize);
    ((Script*)((struct Struct_0201f040_3*)script))->Execute();
}
