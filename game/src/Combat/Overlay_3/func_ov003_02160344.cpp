#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/GameResources.h"

// USA: func_ov003_02160344
extern "C" ARM void func_ov003_02160344(char* arg0) {
    char* var5 = (char*)GetGameResources() + 0x35c;
    int var6 = 0;
    var5 = var5 + 0x4000;
    for (; var6 < 4; var6++) {
        int* var7 = *(int**)(arg0 + 0x394);
        if (var7 == 0) return;
        int var8 = var7[var6];
        if (var8 == 0) continue;
        char* var9 = var5 + var6 * 0x30;
        if (var9 != 0) {
            sprintf(var9, (const char*)var8);
        }
    }
}
