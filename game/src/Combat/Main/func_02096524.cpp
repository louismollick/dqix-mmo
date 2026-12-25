#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/Script.h"

extern char gQuestIdTablePath_020f14b0[] __attribute__((aligned(4)));
extern Script::OpcodeLookupEntry data_020f1444[];

struct Struct_02109404_2 {
    char unknown_0_[0x10];
    char* pQuestIdTable_10_;
};
extern struct Struct_02109404_2 data_02109404;

// USA: LoadQuestIdTable_02096524
extern "C" ARM void LoadQuestIdTable_02096524(char* questManager) {
    unsigned int fileSize;
    Script script;

    BackgroundLoader::AddLockGlobal();
    void* fileData = LoadFileIntoMemory(gQuestIdTablePath_020f14b0, g_fileScratchSpace, &fileSize);
    if (fileData != 0) {
        char* questIdTable = questManager + 0xac;
        struct Struct_02109404_2* scriptContext = &data_02109404;
        scriptContext->pQuestIdTable_10_ = questIdTable;
        unsigned int length = fileSize;
        script.Initialize();
        script.SetOpcodeLookup(data_020f1444);
        script.Load(fileData, length);
        script.Execute();
    }
    BackgroundLoader::RemoveLockGlobal();
}
