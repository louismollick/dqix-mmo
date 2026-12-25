#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;
struct Struct_0207ed1c;

extern "C" void AllocateMenuLayoutWindowEntries_0207efdc(struct Struct_0207ed1c* windowEntries, SafeAllocator* allocator, int capacity);

extern void* gMenuLayoutWindowScriptContext_02108ed8[2];

// USA: RunAllocateMenuLayoutWindowEntriesCommand_0207ed1c
extern "C" ARM int RunAllocateMenuLayoutWindowEntriesCommand_0207ed1c(struct Struct_0201c1c8* params) {
    AllocateMenuLayoutWindowEntries_0207efdc((struct Struct_0207ed1c*)gMenuLayoutWindowScriptContext_02108ed8[1], (SafeAllocator*)gMenuLayoutWindowScriptContext_02108ed8[0], (short)((Script::Parameter*)params)->ToInt());
    return 1;
}
