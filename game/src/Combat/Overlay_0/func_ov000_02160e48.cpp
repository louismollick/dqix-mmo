#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/OverlayId.h"

extern int data_ov000_02184220;
extern "C" void SetCurrentSubOverlay_020a1fd4(unsigned char subOverlayEntry);

#if defined(jpn)
enum { Enum_ov000_02160e48_3752 = 0xe24, Enum_ov000_02160e48_30512 = 0x7920 };
#else
enum { Enum_ov000_02160e48_3752 = 0xea8, Enum_ov000_02160e48_30512 = 0x7730 };
#endif

// USA: QueueActionDisplayLoad_ov000_02160e48
extern "C" ARM void QueueActionDisplayLoad_ov000_02160e48(void* battleScene) {
    *(int*)((char*)battleScene + Enum_ov000_02160e48_3752) = 0x13;
    *(int*)((char*)battleScene + Enum_ov000_02160e48_3752 + 4) = 0;
    data_ov000_02184220 = 1;
    *(short*)((char*)battleScene + Enum_ov000_02160e48_30512) = BackgroundLoader::GetInstance()->QueueLoadOverlay(OVERLAY_ID(25));
    SetCurrentSubOverlay_020a1fd4(4);
}
