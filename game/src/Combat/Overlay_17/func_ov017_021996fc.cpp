#include <globaldefs.h>
#include "Combat/MapDisplay.h"
#include "Graphics/BGLayer.h"

struct TextWindowManager_0205cfd4;
extern "C" void InitTextWindowManager_0205cfd4(struct TextWindowManager_0205cfd4* windowManager);


extern "C" void InitTextWindow_0204c684(void*);

// USA: ResetGestureMenu_ov017_021996fc
extern "C" ARM void ResetGestureMenu_ov017_021996fc(unsigned char* gameResources) {
#if defined(jpn)
 enum {Enum_ov017_021996fc_3248=0xa90, Enum_ov017_021996fc_180=0x294, Enum_ov017_021996fc_244=0x2d4, Enum_ov017_021996fc_15360=0x3800, Enum_ov017_021996fc_16384=0x3000, Enum_ov017_021996fc_116=0xe54, Enum_ov017_021996fc_120=0xe58, Enum_ov017_021996fc_124=0xe5c, Enum_ov017_021996fc_128=0xe60, Enum_ov017_021996fc_132=0xe64};
#else
 enum {Enum_ov017_021996fc_3248=0xcb0, Enum_ov017_021996fc_180=0xb4, Enum_ov017_021996fc_244=0xf4, Enum_ov017_021996fc_15360=0x3c00, Enum_ov017_021996fc_16384=0x4000, Enum_ov017_021996fc_116=0x74, Enum_ov017_021996fc_120=0x78, Enum_ov017_021996fc_124=0x7c, Enum_ov017_021996fc_128=0x80, Enum_ov017_021996fc_132=0x84};
#endif
    InitTextWindowManager_0205cfd4(*(struct TextWindowManager_0205cfd4**)(gameResources + 0x3000 + Enum_ov017_021996fc_3248));

    for (int i = 0; i < 2; i++) {
        ((BGLayer*)((struct BGLayer_02020cb8*)(gameResources + Enum_ov017_021996fc_180 + Enum_ov017_021996fc_15360 + i * 0x20)))->Reset();
    }

    for (int i = 0; i < 4; i++) {
        InitTextWindow_0204c684(gameResources + Enum_ov017_021996fc_244 + Enum_ov017_021996fc_15360 + i * 0xe0);
    }

    *(int*)(gameResources + Enum_ov017_021996fc_16384 + Enum_ov017_021996fc_116) = 0;
    *(int*)(gameResources + Enum_ov017_021996fc_16384 + Enum_ov017_021996fc_120) = 0;
    *(int*)(gameResources + Enum_ov017_021996fc_16384 + Enum_ov017_021996fc_124) = -1;
    *(int*)(gameResources + Enum_ov017_021996fc_16384 + Enum_ov017_021996fc_128) = 0;
    *(int*)(gameResources + Enum_ov017_021996fc_16384 + Enum_ov017_021996fc_132) = 0;
}
