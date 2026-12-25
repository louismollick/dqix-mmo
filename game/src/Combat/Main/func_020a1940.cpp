#include <globaldefs.h>
#include "NitroSDK/Filesystem/OverlayFSManagement.h"
#include "Resource/ResourceMutex.h"
#include "NitroSDK/Mutex.h"

extern "C" int UnloadOverlay_020a1bb4(unsigned int overlayId);
extern "C" void SleepOrCycleCurrentContext_020d9834(int milliseconds);
bool LoadCompressedOverlay(const OverlayMetadata& overlay);
void DecompressAndStaticInitializeOverlay(const OverlayMetadata& overlay);

extern volatile int gOverlaySlotSetIndex_01ffd348;
struct Struct_01ffd364 {
    volatile signed char overlayIds_0_[6];
};
extern Struct_01ffd364 gLoadedOverlayIds_01ffd364[8];
extern volatile unsigned char gIsOverlayLoadingOrUnloading_01ffd340;
extern volatile unsigned char gIsOverlayMutexEnabled_01ffd344;
extern Mutex gLoadedOverlaysMutex_01ffd34c;
extern OverlayMetadata gOverlayMetadataTable_01ffd394[35];

struct Struct_020e8f20_2 {
    int slot_0_;
    int unknown_4_;
};
extern Struct_020e8f20_2 gOverlaySlotTable_020e8f20[35];

// USA: LoadOverlay_020a1940
extern "C" ARM int LoadOverlay_020a1940(int overlayId) {
    int isLoaded = 0;
    if ((unsigned int)overlayId < 35) {
        Struct_020e8f20_2* overlaySlots;
        int slotSetIndex = gOverlaySlotSetIndex_01ffd348;
        overlaySlots = gOverlaySlotTable_020e8f20;
        Struct_01ffd364* const loadedOverlays = &gLoadedOverlayIds_01ffd364[slotSetIndex];
        int slot = overlaySlots[overlayId].slot_0_;
        signed char loadedOverlayId = loadedOverlays->overlayIds_0_[slot];
        if (loadedOverlayId != overlayId) {
            UnloadOverlay_020a1bb4(loadedOverlayId);
            while (gIsOverlayLoadingOrUnloading_01ffd340 != 0) {
                SleepOrCycleCurrentContext_020d9834(0);
            }
            gIsOverlayLoadingOrUnloading_01ffd340 = 1;
            LockResourceMutex();
            OverlayMetadata* const overlayMetadata = gOverlayMetadataTable_01ffd394;
            LoadCompressedOverlay(overlayMetadata[overlayId]);
            DecompressAndStaticInitializeOverlay(overlayMetadata[overlayId]);
            UnlockResourceMutex();
            gIsOverlayLoadingOrUnloading_01ffd340 = 0;
            if (gIsOverlayMutexEnabled_01ffd344 != 0) {
                LockMutex(&gLoadedOverlaysMutex_01ffd34c);
            }
            loadedOverlays->overlayIds_0_[overlaySlots[overlayId].slot_0_] = (signed char)overlayId;
            if (gIsOverlayMutexEnabled_01ffd344 != 0) {
                UnlockMutex(&gLoadedOverlaysMutex_01ffd34c);
            }
            isLoaded = 1;
        } else {
            isLoaded = 1;
        }
    }
    return isLoaded;
}
