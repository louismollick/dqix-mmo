#include <globaldefs.h>

#if defined(jpn)
#define data_020f1628 data_020f1790
#endif

#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/Script.h"

extern char data_020f1628[];
extern Script::OpcodeLookupEntry data_020f1608[];

struct Struct_0209a3dc { void* pEntries_0_; };
extern struct Struct_0209a3dc* gLoadingSkillTable_02109ba4;

// USA: LoadSkillBonusTable_0209a3dc
extern "C" ARM void LoadSkillBonusTable_0209a3dc(struct Struct_0209a3dc* table, void* entries) {
    unsigned int scriptSize;
    Script runner;

    BackgroundLoader::AddLockGlobal();

    void* scriptData = LoadFileIntoMemory(data_020f1628, g_fileScratchSpace, &scriptSize);
    if (scriptData != NULL) {
        table->pEntries_0_ = entries;
        gLoadingSkillTable_02109ba4 = table;
        runner.Initialize();
        runner.SetOpcodeLookup(data_020f1608);
        runner.Load(scriptData, scriptSize);
        runner.Execute();
        gLoadingSkillTable_02109ba4 = NULL;
    }
    BackgroundLoader::RemoveLockGlobal();
}
