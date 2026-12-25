#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" void ShowPartyMemberPanels_02027288(unsigned char* subScreenDisplay, int memberIndex);
extern "C" void SetPartyMemberPanelFlags_0202738c(void* subScreenDisplay, int isSet, int flagBits, int memberIndex);

// USA: func_ov017_021c6034
extern "C" ARM void func_ov017_021c6034(signed char* arg0) {
#if defined(jpn)
 enum {Enum_ov017_021c6034_1744=0x4c0};
#else
 enum {Enum_ov017_021c6034_1744=0x6d0};
#endif
    struct LocalWireless_0202c1a4* var0 = (struct LocalWireless_0202c1a4*)func_0202ae18();
    signed char var1 = GetOwnProtagonistObjectIndex_0202c1a4(var0);
    if (arg0[var1] == 1) return;
    int var2 = (int)GetGameResources() + 0x3000;
    unsigned char* var3 = *(unsigned char**)(var2 + Enum_ov017_021c6034_1744);
    for (int var4 = 0; var4 < 4; var4++) {
        if (arg0[var4] == 1) {
            ShowPartyMemberPanels_02027288(var3, var4);
            SetPartyMemberPanelFlags_0202738c(var3, 1, 1, var4);
        }
    }
}
