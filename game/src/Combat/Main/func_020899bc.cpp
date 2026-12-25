#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_020899bc {
    char unknown_0_[8];
    short version_8_;
};

extern struct Struct_020899bc* gPresetScriptContext_02108efc;

// USA: RunSetPresetTableVersionCommand_020899bc
extern "C" ARM int RunSetPresetTableVersionCommand_020899bc(struct Struct_0201c1c8* params) {
    gPresetScriptContext_02108efc->version_8_ = (short)((Script::Parameter*)params)->ToInt();
    return 1;
}
