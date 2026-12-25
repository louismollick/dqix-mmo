#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;
extern void* gPresetScriptContext_02108efc;

// USA: RunSetPresetFemaleNameCountCommand_02089aa0
extern "C" ARM int RunSetPresetFemaleNameCountCommand_02089aa0(struct Struct_0201c1c8* params) {
    *(short*)((char*)gPresetScriptContext_02108efc + 0x18) = ((Script::Parameter*)params)->ToInt();
    return 1;
}
