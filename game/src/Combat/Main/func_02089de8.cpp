#include <globaldefs.h>

#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/Script.h"

extern char gPresetTablePath_020f1088;
extern char gPresetTableFileName_020f109e;
extern Script::OpcodeLookupEntry data_020f1048[];

struct PresetScriptContext_02108efc_4 {
    void* pPresetTable_0_;
    int unknown_4_;
    int unknown_8_;
    void* pAllocator_c_;
};
extern struct PresetScriptContext_02108efc_4 gPresetScriptContext_02108efc;

// USA: LoadPresetTable_02089de8
extern "C" ARM void LoadPresetTable_02089de8(void* table, void* allocator, const char* path) {
    BackgroundLoader::AddLockGlobal();
    unsigned int scriptSize;
    Script runner;
    void* scriptData;
    void* buffer = g_fileScratchSpace;
    unsigned int* outSize = &scriptSize;
    if (path != 0) {
        scriptData = LoadFileIntoMemory(path, buffer, outSize);
    } else {
        #if defined(jpn)
        scriptData = LoadFileIntoMemory(&gPresetTablePath_020f1088, buffer, outSize);
#else
        scriptData = ExtractFileFromGP2((const char*)(&gPresetTablePath_020f1088), (const char*)(&gPresetTableFileName_020f109e), (unsigned int*)(outSize));
#endif
    }
    if (scriptData != 0) {
        gPresetScriptContext_02108efc.pPresetTable_0_ = table;
        gPresetScriptContext_02108efc.pAllocator_c_ = allocator;
        gPresetScriptContext_02108efc.unknown_8_ = 0;
        gPresetScriptContext_02108efc.unknown_4_ = 0;
        runner.Initialize();
        runner.SetOpcodeLookup(data_020f1048);
        runner.Load(scriptData, scriptSize);
        runner.Execute();
    }
    BackgroundLoader::RemoveLockGlobal();
}
