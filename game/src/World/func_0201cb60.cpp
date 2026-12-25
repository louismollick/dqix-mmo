#include "Combat/Main/ElementLookup.h"
#include "GameState/GameState.h"
#include "Resource/Script.h"
#include "World/ZoneWarpScript.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_02011584 func_020112f4
#endif

// USA: ReadZoneExitParams_0201cb60
extern "C" ARM bool ReadZoneExitParams_0201cb60(Script::Parameter *params, int numParams, Struct_020134e0::Struct_0201cb60_3 &zoneExit) {
    Script::Parameter *paramsStart = params;
    MapList_0201cb60_2 *mapList       = static_cast<MapList_0201cb60_2 *>(func_02011584(GameState::GetInstance()));

    zoneExit.unknown_0_ = (params++)->ToInt();
    if (paramsStart[1].type == 0) {
        MapListEntry_0201cb60 *entry = FindMapListEntryByShortName_0209998c(mapList, (params++)->ToString());
        if (entry == NULL) return false;
        zoneExit.destinationZoneId_1c_ = entry->zoneId_0_;
    } else {
        zoneExit.destinationZoneId_1c_ = (params++)->ToInt();
    }
    zoneExit.unknown_64_[0] = (params++)->ToInt();
    zoneExit.unknown_64_[1] = (params++)->ToInt();

    Vector3fix var3;
    params           = params->ToVec3fix(&var3);
    zoneExit.unknown_20_[0] = var3;
    zoneExit.arrivalFacing_50_    = 4096.0f * (params++)->ToFloat();

    if (numParams - (params - paramsStart) > 0) {
        zoneExit.unknown_6c_ = (params++)->ToInt();
    }
    if (numParams - (params - paramsStart) > 0) {
        params           = params->ToVec3fix(&var3);
        zoneExit.unknown_20_[1] = var3;
        params           = params->ToVec3fix(&var3);
        zoneExit.unknown_20_[2] = var3;
        params           = params->ToVec3fix(&var3);
        zoneExit.unknown_20_[3] = var3;
    }
    return true;
}

// USA: func_0201ccc8
extern "C" ARM int func_0201ccc8(Script::Parameter *arg0, int arg1) {
    Struct_020134e0::Struct_0201cb60_3 var0;
    var0.InitZoneExit_0201ce10();
    Script::Parameter *var1 = arg0;
    fix32_t var2      = (int) (4096.0f * (var1++)->ToFloat());
    fix32_t var3      = (int) (4096.0f * (var1++)->ToFloat());
    fix32_t var4      = (int) (4096.0f * (var1++)->ToFloat());
    fix32_t var5      = (int) (4096.0f * (var1++)->ToFloat()) / 2;
    fix32_t var6      = (int) (4096.0f * (var1++)->ToFloat()) / 2;
    fix32_t var7      = (int) (4096.0f * (var1++)->ToFloat()) / 2;

    fix32_t var8 = var2 + var5;
    fix32_t var9 = var2 - var5;
    fix32_t var10 = var3 + var6;
    fix32_t var11 = var3 - var6;
    fix32_t var12 = var4 + var7;
    fix32_t var13 = var4 - var7;

    var0.center_58_[1] = var3;
    var0.corners_4_[0]  = var8;
    var0.center_58_[0] = var2;
    var0.center_58_[2] = var4;
    var0.corners_4_[1]  = var10;
    var0.corners_4_[2]  = var12;
    var0.corners_4_[3]  = var9;
    var0.corners_4_[4]  = var11;
    var0.corners_4_[5]  = var13;

    if (!ReadZoneExitParams_0201cb60(var1, arg1 - (var1 - arg0), var0)) return 0;
    gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_->AppendZoneExit_0201e574(var0);
    return 1;
}
