#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_0209a77c_2;
struct Struct_0209a93c;
extern "C" void AppendSpellTableEntry_0209a93c(struct Struct_0209a93c* table, struct Struct_0209a77c_2* entry);

extern struct Struct_0209a93c* data_02109ba8;

struct Struct_0209a77c {
    unsigned short spellId_0_;
    unsigned short actionId_2_;
};

// USA: RunAppendSpellTableEntryCommand_0209a77c
extern "C" ARM int RunAppendSpellTableEntryCommand_0209a77c(void* params) {
    struct Struct_0209a77c entry;
    entry.spellId_0_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)params))->ToInt();
    entry.actionId_2_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)((char*)params + 8)))->ToInt();
    AppendSpellTableEntry_0209a93c(data_02109ba8, (struct Struct_0209a77c_2*)&entry);
    return 1;
}
