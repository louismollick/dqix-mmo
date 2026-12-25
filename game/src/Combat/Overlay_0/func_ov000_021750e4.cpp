#include "host.h"
#include <globaldefs.h>
#include "std_library_functions.h"
#include "Graphics/BGLayer.h"

extern "C" int GetHPLevel_ov000_02170c7c(void* panel);
extern short gPartyMemberPanelHPLevelColors_ov000_021833a0[];

// USA: func_ov000_021750e4
extern "C" ARM void func_ov000_021750e4(char* arg0) {
    char* var0;
    int var1;
    for (var1 = 0; var1 < 4; var1++) {
        int var2;
        signed char var3 = *(signed char*)(arg0 + var1 + 0x6c);
        enum { Enum_ov000_021750e4_1096 = 0x448 };
        var0 = arg0 + 0x958 + var3 * Enum_ov000_021750e4_1096;
        int var4 = *(int*)(var0 + 0x4c);
        int var5 = (var4 >= 0 && var4 <= 3) ? 1 : 0;
        if (!var5) continue;
        var2 = 0;
        int var6 = GetHPLevel_ov000_02170c7c(var0);
        switch (var6) {
        case 4: var2 = 1; break;
        case 5: var2 = 2; break;
        case 6: var2 = 3; break;
        }
        memcpy(*(void**)(arg0 + 0x178), &gPartyMemberPanelHPLevelColors_ov000_021833a0[var2], 2);
        // The battle panel uses the same four inks as the default window palette.
        static const int ink[] = {10, 13, 11, 9};
        host_canvas_palette(*(void**)(arg0 + 0x178), ink[var2]);
        ((BGLayer*)(arg0 + 0x8c4))->UploadPaletteData(var4 + 2, 0xa, (const void*)(*(void**)(arg0 + 0x178)), 2);
    }
}
