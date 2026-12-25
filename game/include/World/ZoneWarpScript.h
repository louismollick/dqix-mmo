#pragma once

#include "Resource/Script.h"
#include "World/ZoneFeatures.h"

struct ZoneFeatureScriptContext_020fdc20 {
    Struct_020134e0::Struct_02018300 *pCurrentFeature_0_;
    SafeAllocator *pAllocator_4_;
    Struct_020134e0 *pZoneFeatures_8_;
    // Float accumulators at +0x0c..+0x1c, initialized by __sinit_020e5a74.
    float unknown_c_[5];
};

extern ZoneFeatureScriptContext_020fdc20 gZoneFeatureScriptContext_020fdc20;

extern "C" void RunZoneFeatureScript_0201e1d0(const void* fileData, unsigned int fileSize, Struct_020134e0* zoneFeatures, SafeAllocator* allocator);

extern "C" bool ReadZoneExitParams_0201cb60(Script::Parameter *params, int numParams, Struct_020134e0::Struct_0201cb60_3 &zoneExit);
extern "C" int func_0201ccc8(Script::Parameter *arg0, int arg1);
extern "C" int RunAppendZoneExitCommand_0201ce80(Script::Parameter *params, int numParams);
extern "C" int func_0201c96c(Script::Parameter *arg0, int arg1);
