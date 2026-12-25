#include <globaldefs.h>
#include "Resource/GameResources.h"

// USA: IsEventPlaying_020ae4c8
extern "C" ARM bool IsEventPlaying_020ae4c8() {
    int gameResources = (int)GetGameResources();
#if defined(jpn)
    int eventTask = *(int*)(gameResources + 0x3524);
#else
    int eventTask = *(int*)(gameResources + 0x3734);
#endif
    return *(unsigned short*)(eventTask + 0xa) == 4;
}
