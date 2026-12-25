#include <globaldefs.h>
#include "Resource/FontBankLoader.h"

#if defined(jpn)
enum { Enum_ov003_0216d84c_1004 = 0x27c };
#else
enum { Enum_ov003_0216d84c_1004 = 0x3ec };
#endif

// USA: UpdateInnReceptionFontLoad_ov003_0216d84c
extern "C" ARM void UpdateInnReceptionFontLoad_ov003_0216d84c(void* reception) {
    char* receptionBytes = (char*)reception;
    if (!(*(unsigned char*)(receptionBytes + 0x1000 + Enum_ov003_0216d84c_1004) & 1)) return;
    short fontLoadStep = *(short*)(receptionBytes + 8);
    if (fontLoadStep == 0) {
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        RequestFontLoad_02094b34(fontLoader, 0x1f5, 0x66, 0, 0);
        *(short*)(receptionBytes + 8) = 1;
    } else if (fontLoadStep == 1) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) != 0) {
            *(unsigned char*)(receptionBytes + 0x1000 + Enum_ov003_0216d84c_1004) &= ~1;
            *(short*)(receptionBytes + 8) = -1;
        }
    }
}
