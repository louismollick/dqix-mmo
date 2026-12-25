#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_0209a97c;
struct Struct_0209a7bc;
extern "C" void AppendSpellTableListEntry_0209a97c(struct Struct_0209a97c* table, int listIndex, struct Struct_0209a7bc* entry);

extern struct Struct_0209a97c* data_02109ba8;

struct Struct_0209a7bc_2 {
    unsigned short spellId_0_;
    unsigned short requiredLevel_2_;
};

// USA: RunAppendSpellTableListEntryCommand_0209a7bc
extern "C" ARM int RunAppendSpellTableListEntryCommand_0209a7bc(void* params) {
    int listIndex = ((Script::Parameter*)((struct Struct_0201c1c8*)params))->ToInt();
    struct Struct_0209a7bc_2 listEntry;
    listEntry.spellId_0_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)((char*)params + 8)))->ToInt();
    listEntry.requiredLevel_2_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)((char*)params + 0x10)))->ToInt();
    AppendSpellTableListEntry_0209a97c(data_02109ba8, listIndex, (struct Struct_0209a7bc*)&listEntry);
    return 1;
}
