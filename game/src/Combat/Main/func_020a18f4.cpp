#include <globaldefs.h>

extern int gOverlaySlotSetIndex_01ffd348;
extern signed char gLoadedOverlayIds_01ffd364;

struct Struct_020e8f20 {
    int slot_0_;
    int unknown_4_;
};
extern struct Struct_020e8f20 gOverlaySlotTable_020e8f20[];

// USA: IsOverlayLoaded_020a18f4
extern "C" ARM int IsOverlayLoaded_020a18f4(unsigned int overlayId) {
    int var0 = 0;
    if (overlayId < 0x23) {
        signed char* var1 = &gLoadedOverlayIds_01ffd364 + gOverlaySlotSetIndex_01ffd348 * 6;
        var0 = ((int)overlayId == var1[gOverlaySlotTable_020e8f20[overlayId].slot_0_]);
    }
    return var0;
}
