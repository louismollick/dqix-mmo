#include <globaldefs.h>
#include "NitroSDK/Cache.h"

extern "C" int GetScreenOAMBuffer_020db2dc(int indicator, int isSubScreen);
void DMAMemsetSynchronous(int, unsigned int, unsigned int, unsigned int);
void CleanCacheRange(const void* addr, unsigned int size);

typedef void (*Type_01ff8b48)(int, int, int);
extern Type_01ff8b48 gLoadToOAMProcs_020f2904[];

// USA: ClearScreenOAM_020db304
extern "C" ARM void ClearScreenOAM_020db304(int indicator, int isSubScreen) {
    int oamBuffer = GetScreenOAMBuffer_020db2dc(indicator, isSubScreen);
    DMAMemsetSynchronous(3, oamBuffer, 0xc0, 0x400);
    CleanInvalidateCacheRange((const void*)((const void*)(oamBuffer)), 0x400);
    gLoadToOAMProcs_020f2904[isSubScreen](oamBuffer, 0, 0x400);
    CleanCacheRange((const void*)(oamBuffer), 0x400);
}
