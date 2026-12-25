#include <globaldefs.h>

enum { Enum_ov000_02160f08_1888 = 0x760, Enum_ov000_02160f08_12288 = 0x3000 };

// USA: GetBattleUI_ov000_02160f08
extern "C" ARM void* GetBattleUI_ov000_02160f08(void* battleScene) {
    return (char*)battleScene + Enum_ov000_02160f08_1888 + Enum_ov000_02160f08_12288;
}
