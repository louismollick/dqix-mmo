#include <globaldefs.h>
#include "World/ZoneFeatures.h"
#include "Resource/Script.h"

class SafeAllocator;
struct Struct_0201c1c8;
struct Struct_0201e25c;

struct Struct_020fdc20_2 {
    int unknown_0_;
    SafeAllocator* pAllocator_4_;
    struct Struct_0201e25c* pZoneFeatures_8_;
};
extern struct Struct_020fdc20_2 gZoneFeatureScriptContext_020fdc20;

// USA: RunAllocateBMDJPlacementsCommand_0201c79c
extern "C" ARM int RunAllocateBMDJPlacementsCommand_0201c79c(Script::Parameter* params, int) {
    struct Struct_0201c1c8* capacityParam = (struct Struct_0201c1c8*)params;
    int capacity = ((Script::Parameter*)capacityParam)->ToInt();
    ((Struct_020134e0*)gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_)->AllocateBMDJPlacements_0201e25c(capacity, gZoneFeatureScriptContext_020fdc20.pAllocator_4_);
    return 1;
}
