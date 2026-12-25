#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;
extern void* gPresetScriptContext_02108efc;

// USA: RunSetPresetMaleNameCountCommand_020899dc
extern "C" ARM int RunSetPresetMaleNameCountCommand_020899dc(struct Struct_0201c1c8* params) {
    *(short*)((char*)gPresetScriptContext_02108efc + 0x10) = ((Script::Parameter*)params)->ToInt();
    return 1;
}
