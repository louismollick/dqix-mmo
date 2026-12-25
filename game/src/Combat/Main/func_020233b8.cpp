#include "NitroSDK/Memory.h"
#include <globaldefs.h>
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"

extern "C" int GetMessageWindow_020421a0(void);
extern "C" void WaitForVBlank_020c9820(void);
extern "C" void func_02023218(void* arg0, void* arg1, int arg2);
extern "C" void LoadToSubObjVRAM(void* buf, int a1, int a2);

// USA: func_020233b8
extern "C" ARM int func_020233b8(void* arg0, int arg1)
{
    void* var0 = (void*)GetMessageWindow_020421a0();
    int var1 = 0;
    int var2 = var1;
    void* var3 = *(void**)((char*)var0 + 0x60);
    int var4 = 0x40;
    while (var2 < 0x13)
    {
        VectorizedInvertedMemcpy((char*)arg0 + 0xbf0, (char*)var3 + var1, var4);
        var1 += 0x40;
        var2++;
    }

    func_02023218(arg0, var3, 0);
    if (arg1 != 0)
    {
        WaitForVBlank_020c9820();
    }

    CleanInvalidateCacheRange((const void*)(var3), 0x4c0);
    LoadToSubObjVRAM(var3, 0x2c00, 0x4c0);

    return 1;
}

