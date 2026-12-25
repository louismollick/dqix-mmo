#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "World/ZoneFeatures.h"
#include "Resource/Script.h"

struct Struct_0201e634;
struct Struct_0201c1c8;

struct Struct_020fdc20_6 {
    int unknown_0_;
    SafeAllocator* pAllocator_4_;
    Struct_0201e634* pZoneFeatures_8_;
};
extern Struct_020fdc20_6 gZoneFeatureScriptContext_020fdc20;

// USA: RunAllocateZoneFeaturesCommand_0201d01c
extern "C" ARM int RunAllocateZoneFeaturesCommand_0201d01c(Script::Parameter* params, int) {
    Struct_0201c1c8* capacityParam = (Struct_0201c1c8*)params;
    ((Struct_020134e0*)gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_)->AllocateZoneFeatures_0201e634(((Script::Parameter*)capacityParam)->ToInt(), gZoneFeatureScriptContext_020fdc20.pAllocator_4_);
    return 1;
}
