#include <globaldefs.h>
#include "Resource/Script.h"
#include "Combat/CombatScriptContext.h"

#include "std_library_functions.h"

struct Struct_0201c3a4;

// USA: RunSetMinimapBackgroundCommand_0201f634
extern "C" ARM int RunSetMinimapBackgroundCommand_0201f634(const Script::Parameter* params) {
    const Script::Parameter* paramList = params;
    strcpy(data_020fdc4c.pSubScreenDisplay_10_ + 0x548, paramList[0].ToString());
    return 1;
}
