#include <globaldefs.h>
#include "Graphics/LightingManager.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

extern signed char gMusicIndicesByBaseIndex_020e8ed8[];

// USA: ResolveBaseMusicIndex_0209caf0
extern "C" ARM int ResolveBaseMusicIndex_0209caf0(int baseMusicIndex) {
    void* lightingManager;
    signed char musicIndex;
    if ((unsigned int)baseMusicIndex >= 0x2f) {
        return -1;
    }
    lightingManager = LightingManager::GetInstance();
    if (*(int*)((char*)lightingManager + 0x98) == 0) {
        musicIndex = gMusicIndicesByBaseIndex_020e8ed8[baseMusicIndex];
        if (musicIndex == 3) return 4;
        if (musicIndex == 5) return 6;
    }
    if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18())) {
        musicIndex = gMusicIndicesByBaseIndex_020e8ed8[baseMusicIndex];
        if (musicIndex == 0xe) return 0x10;
    }
    return gMusicIndicesByBaseIndex_020e8ed8[baseMusicIndex];
}
