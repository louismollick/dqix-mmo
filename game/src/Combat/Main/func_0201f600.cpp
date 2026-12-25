#include <globaldefs.h>
#include "Resource/Script.h"
#include "Combat/CombatScriptContext.h"

struct Struct_0201d530;

// USA: func_0201f600
extern "C" ARM int func_0201f600(Script::Parameter* arg0) {
    const Script::Parameter* var0 = arg0;
    float var1 = 4096.0f * var0[0].ToFloat();
    *(int*)(data_020fdc4c.pSubScreenDisplay_10_ + 0x38) = (int)var1;
    return 1;
}
