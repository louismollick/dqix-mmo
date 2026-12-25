#include <globaldefs.h>

enum { Enum_ov025_021e88b8_28665 = 0x6ff9 };

extern "C" void* GetBattleScene_ov000_02160130(void);

// USA: func_ov025_021e88b8
extern "C" ARM int func_ov025_021e88b8(void) {
    void* var0 = GetBattleScene_ov000_02160130();
    if (var0) {
        *((char*)var0 + Enum_ov025_021e88b8_28665) = 1;
    }
    return 1;
}
