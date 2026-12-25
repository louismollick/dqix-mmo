#include "NitroSDK/Memory.h"
#include <globaldefs.h>
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"

extern "C" int GetMessageWindow_020421a0(void);
extern "C" void WaitForVBlank_020c9820(void);
extern "C" void DrawMapNamePlateText_020230fc(void* subScreenDisplay, void* tileBuffer, int tileOffset);
extern "C" void LoadToSubObjVRAM(void* buf, int a1, int a2);

// USA: UploadMapNamePlate_02023330
extern "C" ARM int UploadMapNamePlate_02023330(void* subScreenDisplay, int isWaitingForVBlank)
{
    void* messageWindow = (void*)GetMessageWindow_020421a0();
    int tileOffset = 0;
    int i = tileOffset;
    void* tileBuffer = *(void**)((char*)messageWindow + 0x60);
    int tileSize = 0x40;
    while (i < 0x12)
    {
        VectorizedInvertedMemcpy((char*)subScreenDisplay + 0xbf0, (char*)tileBuffer + tileOffset, tileSize);
        tileOffset += 0x40;
        i++;
    }

    DrawMapNamePlateText_020230fc(subScreenDisplay, tileBuffer, 0);
    if (isWaitingForVBlank != 0)
    {
        WaitForVBlank_020c9820();
    }

    CleanInvalidateCacheRange((const void*)(tileBuffer), 0x480);
    LoadToSubObjVRAM(tileBuffer, 0x2c20, 0x480);

    return 1;
}

