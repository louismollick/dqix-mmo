#include <globaldefs.h>
#include "Resource/FontBankLoader.h"

// USA: UpdateChurchFontLoad_ov003_02159464
extern "C" ARM void UpdateChurchFontLoad_ov003_02159464(void* church) {
    unsigned char* churchBytes = (unsigned char*)church;
    FontLoader_0208cb08* fontLoader;
    unsigned char step;
    if (churchBytes[0x59d] == 0) return;
    fontLoader = GetFontLoader_02094a00();
    step = churchBytes[0x59e];
    if (step == 0) {
        RequestSingleFontLoad_02094b30(fontLoader, 0x200, 1);
        churchBytes[0x59e] = churchBytes[0x59e] + 1;
        return;
    }
    if (step != 1) return;
    if (UpdateFontLoad_02094b4c(fontLoader) != 0) {
        churchBytes[0x59d] = 0;
        churchBytes[0x59e] = 0;
    }
}
