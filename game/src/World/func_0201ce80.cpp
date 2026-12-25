#include "World/ZoneWarpScript.h"

// USA: RunAppendZoneExitCommand_0201ce80
extern "C" ARM int RunAppendZoneExitCommand_0201ce80(Script::Parameter *params, int numParams) {
    Script::Parameter *paramsStart = params;
    Struct_020134e0::Struct_0201cb60_3 zoneExit;
    zoneExit.InitZoneExit_0201ce10();
    fix32_t centerX     = (int) (4096.0f * (params++)->ToFloat());
    fix32_t centerY     = (int) (4096.0f * (params++)->ToFloat());
    fix32_t centerZ     = (int) (4096.0f * (params++)->ToFloat());
    fix32_t halfSizeX = (int) (4096.0f * (params++)->ToFloat()) / 2;
    fix32_t halfSizeY = (int) (4096.0f * (params++)->ToFloat()) / 2;
    fix32_t halfSizeZ = (int) (4096.0f * (params++)->ToFloat()) / 2;

    zoneExit.corners_4_[0] = centerX + halfSizeX;
    zoneExit.corners_4_[1] = centerY + halfSizeY;
    zoneExit.corners_4_[2] = centerZ + halfSizeZ;
    zoneExit.corners_4_[3] = centerX - halfSizeX;
    zoneExit.corners_4_[4] = centerY - halfSizeY;
    zoneExit.corners_4_[5] = centerZ - halfSizeZ;

    zoneExit.center_58_[0] = centerX;
    zoneExit.center_58_[1] = centerY;
    zoneExit.center_58_[2] = centerZ;

    zoneExit.angle_52_ = 4096.0f * (params++)->ToFloat();

    fix32_t halfSizeXSq = FIX32_MULTIPLY(halfSizeX, halfSizeX);
    fix32_t halfSizeZSq = FIX32_MULTIPLY(halfSizeZ, halfSizeZ);
    zoneExit.maxDistanceSq_54_               = halfSizeZSq;
    zoneExit.maxDistanceSq_54_               = halfSizeXSq + halfSizeZSq;

    if (!ReadZoneExitParams_0201cb60(params, numParams - (params - paramsStart), zoneExit)) return 0;
    gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_->AppendZoneExit_0201e574(zoneExit);
    return 1;
}
