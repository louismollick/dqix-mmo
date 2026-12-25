#include <globaldefs.h>

#include "World/ZoneWarpScript.h"

extern Script::OpcodeLookupEntry data_020ef388[];

// USA: RunZoneFeatureScript_0201e1d0
extern "C" ARM void RunZoneFeatureScript_0201e1d0(const void* fileData, unsigned int fileSize, Struct_020134e0* zoneFeatures, SafeAllocator* allocator) {
    if (fileSize == 0) return;
    gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_ = zoneFeatures;
    gZoneFeatureScriptContext_020fdc20.pAllocator_4_ = allocator;
    gZoneFeatureScriptContext_020fdc20.pCurrentFeature_0_ = 0;
    Script runner;
    runner.Initialize();
    runner.SetOpcodeLookup(data_020ef388);
    runner.Load(fileData, fileSize);
    runner.Execute();
    gZoneFeatureScriptContext_020fdc20.pZoneFeatures_8_ = 0;
    gZoneFeatureScriptContext_020fdc20.pAllocator_4_ = 0;
    gZoneFeatureScriptContext_020fdc20.pCurrentFeature_0_ = 0;
}
