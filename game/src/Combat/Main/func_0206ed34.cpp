#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

// USA: RunFieldMonsterDataScriptEntryCountCommand_0206ed34
extern "C" ARM int RunFieldMonsterDataScriptEntryCountCommand_0206ed34(struct Struct_0201c1c8* params) {
    ((Script::Parameter*)params)->ToInt();
    return 1;
}
