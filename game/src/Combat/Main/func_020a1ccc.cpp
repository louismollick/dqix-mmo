#include <globaldefs.h>
#include "NitroSDK/Mutex.h"
#include "Resource/ResourceMutex.h"
#include "NitroSDK/Filesystem/OverlayFSManagement.h"

#if defined(jpn)
#define func_020a1ccc func_020a3a44
#endif

extern "C" void SleepOrCycleCurrentContext_020d9834(int milliseconds);
extern "C" void func_020cd584(OverlayMetadata* arg0);

extern volatile int gOverlaySlotSetIndex_01ffd348;
extern volatile unsigned char gIsOverlayMutexEnabled_01ffd344;
extern volatile unsigned char gIsOverlayLoadingOrUnloading_01ffd340;
extern signed char gLoadedOverlayIds_01ffd364;
extern Mutex gLoadedOverlaysMutex_01ffd34c;
extern struct OverlayMetadata gOverlayMetadataTable_01ffd394[35];

struct Struct_020e8f20 {
    int slot_0_;
    int unknown_4_;
};
extern struct Struct_020e8f20 gOverlaySlotTable_020e8f20[];

// USA: func_020a1ccc
extern "C" ARM int func_020a1ccc(unsigned int arg0) {
    int var0 = 0;
    if (arg0 < 0x23) {
    struct Struct_020e8f20* var1;
    int var2 = gOverlaySlotSetIndex_01ffd348;
    var1 = gOverlaySlotTable_020e8f20;

    if (gIsOverlayMutexEnabled_01ffd344) {
        LockMutex(&gLoadedOverlaysMutex_01ffd34c);
    }
#if defined(jpn)
    volatile signed char* var3 = &gLoadedOverlayIds_01ffd364 + var2 * 6;
#else
    signed char* var3 = ((__typeof__(&gLoadedOverlayIds_01ffd364))0x01FFD364) + var2 * 6;
#endif
    int var4 = var1[arg0].slot_0_;
    var3[var4] = arg0 | 0x40;
    if (gIsOverlayMutexEnabled_01ffd344) {
        UnlockMutex(&gLoadedOverlaysMutex_01ffd34c);
    }

    while (gIsOverlayLoadingOrUnloading_01ffd340) {
        SleepOrCycleCurrentContext_020d9834(0);
    }

    gIsOverlayLoadingOrUnloading_01ffd340 = 1;
    LockResourceMutex();
    func_020cd584(&gOverlayMetadataTable_01ffd394[arg0]);
    UnlockResourceMutex();
    gIsOverlayLoadingOrUnloading_01ffd340 = 0;

    if (gIsOverlayMutexEnabled_01ffd344) {
        LockMutex(&gLoadedOverlaysMutex_01ffd34c);
    }
    int var5 = var1[arg0].slot_0_;
    var3[var5] = -1;
    if (gIsOverlayMutexEnabled_01ffd344) {
        UnlockMutex(&gLoadedOverlaysMutex_01ffd34c);
    }

    var0 = 1;
    }
    return var0;
}
