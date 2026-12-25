#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Cache.h"

extern unsigned char g_fileScratchSpace[0x30000];

extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void DestroyMenuHeapTree_ov011_02184604(void* menu, unsigned char* heap);

struct BGControlSave_02074bd0;
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0* save);
struct BGControlSave_02074bf4;
extern "C" void RestoreSubBGControl_02074bf4(struct BGControlSave_02074bf4* save);

extern "C" void LoadToMainBG1CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToMainBG1ScreenData(void* p, int a, int b);
extern "C" int GetMenuLoadTaskId_ov023_021f6bb8(void* objectList);


// USA: func_ov011_02184770
extern "C" ARM void func_ov011_02184770(char* arg0) {
    if (IsLocalWirelessHostDisconnected_ov017_021959b4() != 0 && *(void(**)(void*))(arg0 + 0x1dc) != 0) {
        (*(void(**)(void*))(arg0 + 0x1dc))(arg0);
    }
    *(void**)(arg0 + 0x1dc) = 0;
    DestroyMenuHeapTree_ov011_02184604(arg0, (unsigned char*)arg0);

    volatile unsigned int* var0 = (volatile unsigned int*)0x4000000;
    *var0 = (*var0 & ~0x1f00) | 0x100;

    RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)(arg0 + 0x194));
    RestoreSubBGControl_02074bf4((struct BGControlSave_02074bf4*)(arg0 + 0x194));

    volatile unsigned short* var1 = (volatile unsigned short*)0x4000304;
    int var2 = *(int*)(arg0 + 0x190);
    *var1 = (var2 << 15) | (*var1 & ~0x8000);

    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();

    void* var3 = g_fileScratchSpace;
    memset(var3, 0, 0x600);
    CleanInvalidateCacheRange((const void*)(var3), 0x20);
    LoadToMainBG1CharacterData((int)var3, 0, 0x20);
    CleanInvalidateCacheRange((const void*)(var3), 0x600);
    LoadToMainBG1ScreenData(var3, 0, 0x600);

    unsigned int var4 = *(unsigned int*)(arg0 + 0x1a8);
    volatile unsigned int* var5 = (volatile unsigned int*)0x4000000;
    volatile unsigned int* var6 = (volatile unsigned int*)0x4001000;
    *var5 = (var4 << 8) | (*var5 & ~0x1f00);
    unsigned int var7 = *(unsigned int*)(arg0 + 0x1ac);
    *var6 = (var7 << 8) | (*var6 & ~0x1f00);

    int var8 = (int)BackgroundLoader::GetInstance();
    int var9 = GetMenuLoadTaskId_ov023_021f6bb8(arg0 + 0x118);
    ((BackgroundLoader*)(var8))->RemoveTask((int)(var9));

    BackgroundLoader::RemoveLockGlobal();
    ClearFlags04(GetGameResources(), 0xc0);
}
