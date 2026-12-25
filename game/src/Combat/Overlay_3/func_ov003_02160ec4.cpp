#include <globaldefs.h>
#include "Resource/FontBankLoader.h"

#if defined(jpn)
enum { Enum_ov003_02160ec4_1124 = 0x28c };
enum { Enum_ov003_02160ec4_1191 = 0x2cf };
#else
enum { Enum_ov003_02160ec4_1124 = 0x464 };
enum { Enum_ov003_02160ec4_1191 = 0x4a7 };
#endif

// USA: UpdatePattyMenuFontLoad_ov003_02160ec4
extern "C" ARM void UpdatePattyMenuFontLoad_ov003_02160ec4(void* pattyMenu) {
    char* pattyMenuBytes = (char*)pattyMenu;
    if (!(*(int*)(pattyMenuBytes + Enum_ov003_02160ec4_1124) & 0x1000)) return;
    unsigned char step = *(unsigned char*)(pattyMenuBytes + Enum_ov003_02160ec4_1191);
    if (step == 0) {
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        RequestFontLoad_02094b34(fontLoader, 0x1f5, 0x66, 0, 0);
        *(unsigned char*)(pattyMenuBytes + Enum_ov003_02160ec4_1191) = *(unsigned char*)(pattyMenuBytes + Enum_ov003_02160ec4_1191) + 1;
    } else if (step == 1) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
            *(int*)(pattyMenuBytes + Enum_ov003_02160ec4_1124) &= ~0x1000;
            *(unsigned char*)(pattyMenuBytes + Enum_ov003_02160ec4_1191) = *(unsigned char*)(pattyMenuBytes + Enum_ov003_02160ec4_1191) + 1;
        }
    }
}
