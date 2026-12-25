#include "World/ZoneWarpScript.h"
#include <globaldefs.h>

// USA: RunAppendBMDJPlacementCommand_0201c7c4
extern "C" ARM int RunAppendBMDJPlacementCommand_0201c7c4(Script::Parameter *params, int numParams) {
    const char* var0;
    const char* var1;
    int id;
    Vector3fix var3;
    Script::Parameter *fileNameParam;
    const char* fileName;

    id = params->ToInt();
    fileNameParam = params[1].ToVec3fix(&var3);
    params = fileNameParam + 1;
    fileName = fileNameParam->ToString();
    var0 = NULL;
    var1 = NULL;
    if (numParams >= 6) {
        var0 = params->ToString();
        params++;
    }
    if (numParams >= 7) {
        var1 = params->ToString();
    }
    if (fileName == NULL) return 0;

    {
        Struct_020134e0::Struct_020146fc placement;
        placement.id_0_ = id;
        placement.unknown_4_.unknown1_0_ = var3;
        strcpy(placement.fileName_10_, fileName);
        if (var0 == NULL) placement.unknown_20_[0] = 0; else strcpy(placement.unknown_20_, var0);
        if (var1 == NULL) placement.unknown_30_[0] = 0; else strcpy(placement.unknown_30_, var1);
        gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_->AppendBMDJPlacement_0201e304(placement);
    }
    return 1;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
