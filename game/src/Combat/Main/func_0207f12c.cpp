#include <globaldefs.h>
#include "Resource/Script.h"
#include "Memory/SafeAllocator.h"

struct Struct_0201c1c8;
struct MenuLayoutTextEntryList_0207f12c;

extern "C" void AllocateMenuLayoutTextEntries_0207f594(struct MenuLayoutTextEntryList_0207f12c* textEntries, SafeAllocator* allocator, int capacity);

extern void* gMenuLayoutTextScriptContext_02108ee0[2];

// USA: RunAllocateMenuLayoutTextEntriesCommand_0207f12c
extern "C" ARM int RunAllocateMenuLayoutTextEntriesCommand_0207f12c(Script::Parameter* params) {
    const Script::Parameter* parameters = params;
    AllocateMenuLayoutTextEntries_0207f594((struct MenuLayoutTextEntryList_0207f12c*)gMenuLayoutTextScriptContext_02108ee0[1], (SafeAllocator*)gMenuLayoutTextScriptContext_02108ee0[0], (short)parameters[0].ToInt());
    return 1;
}
