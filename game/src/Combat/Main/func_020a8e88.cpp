#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearMonsterBattleDataOverrides_020a8e88
extern "C" ARM void ClearMonsterBattleDataOverrides_020a8e88(void* overrides) {
    memset(overrides, 0, 0xc);
}
