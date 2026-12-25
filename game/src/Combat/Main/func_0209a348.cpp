#include <globaldefs.h>

#if defined(jpn)
#define data_020f1628 data_020f1790
#endif
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/Script.h"

extern char data_020f1628[];
extern Script::OpcodeLookupEntry data_020f15e8[];

struct Struct_0209a348 { void* pEntries_0_; };
extern struct Struct_0209a348* gLoadingSkillTable_02109ba4;

// USA: LoadSkillTable_0209a348
extern "C" ARM void LoadSkillTable_0209a348(struct Struct_0209a348* table, void* entries) {
    unsigned int scriptSize;
    Script runner;

    BackgroundLoader::AddLockGlobal();

    void* scriptData = LoadFileIntoMemory(data_020f1628, g_fileScratchSpace, &scriptSize);
    if (scriptData != NULL) {
        table->pEntries_0_ = entries;
        gLoadingSkillTable_02109ba4 = table;
        runner.Initialize();
        runner.SetOpcodeLookup(data_020f15e8);
        runner.Load(scriptData, scriptSize);
        runner.Execute();
        gLoadingSkillTable_02109ba4 = NULL;
    }
    BackgroundLoader::RemoveLockGlobal();
}
