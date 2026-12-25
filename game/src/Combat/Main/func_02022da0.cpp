#include <globaldefs.h>
#if defined(jpn)
#include "Resource/MessageSystem.h"
#include "NitroSDK/Memory.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/LoadToVRAM.h"

extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0(void);
extern "C" void DrawMapNamePlateText_020230fc(void* subScreenDisplay, void* tileBuffer, int tileOffset);
extern "C" void WaitForVBlank_020c9820(void);

// JPN: func_02022da0
extern "C" ARM int func_02022da0(void* arg0) {
    char* var0 = GetMessageWindow_020421a0()->unknown_2c_;
    char* var1 = (char*)0x06600000;
    VectorizedInvertedMemcpy(var1 + 0x2c20, var0, 0x480);
    DrawMapNamePlateText_020230fc(arg0, var0, 0);
    WaitForVBlank_020c9820();
    CleanInvalidateCacheRange((const void*)(var0), 0x480);
    LoadToSubObjVRAM(var0, 0x2c20, 0x480);
    return 1;
}
#endif
