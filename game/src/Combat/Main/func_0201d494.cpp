#include "World/ZoneWarpScript.h"
#include <globaldefs.h>

// USA: RunSetZoneDefaultPositionAndFacingCommand_0201d494
extern "C" ARM int RunSetZoneDefaultPositionAndFacingCommand_0201d494(Script::Parameter* params, int numParams) {
    Vector3fix position;
    params = params->ToVec3fix(&position);
    fix32_t facing = fix32ReduceAngle0To2Pi((int)(4096.0f * params->ToFloat()));
    Struct_020134e0* zoneFeatures = gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_;
    zoneFeatures->defaultPosition_70_ = position;
    zoneFeatures->defaultFacing_7c_ = facing;
    return 1;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
