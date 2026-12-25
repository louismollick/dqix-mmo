#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "World/ZoneFeatures.h"
#include "Resource/Script.h"

struct Struct_0201e518;
struct Struct_0201c1c8;

struct Struct_020fdc20_5 {
    int unknown_0_;
    SafeAllocator* pAllocator_4_;
    Struct_0201e518* pZoneFeatures_8_;
};
extern Struct_020fdc20_5 gZoneFeatureScriptContext_020fdc20;

// USA: RunAllocateZoneExitsCommand_0201cb38
extern "C" ARM int RunAllocateZoneExitsCommand_0201cb38(Script::Parameter* params, int) {
    Struct_0201c1c8* capacityParam = (Struct_0201c1c8*)params;
    ((Struct_020134e0*)gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_)->AllocateZoneExits_0201e518(((Script::Parameter*)capacityParam)->ToInt(), gZoneFeatureScriptContext_020fdc20.pAllocator_4_);
    return 1;
}
