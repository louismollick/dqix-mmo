#include <globaldefs.h>

#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/Script.h"
#include "Resource/QuestScriptOwner.h"

unsigned char* data_02109414;
unsigned char data_02109404;
unsigned char data_02109405;
unsigned char data_02109408;
unsigned char data_02109407;
unsigned char data_02109406;
unsigned short data_0210940a;
unsigned short data_0210940c;
SafeAllocator* data_02109410;

struct Struct_0201f040;
struct Struct_0201f040_2;
struct Struct_02013fb4;
struct Struct_0201f040_3;

extern short data_020f13d8;
extern const char gQuestRecordsPath_020f1474[];
extern Script::OpcodeLookupEntry data_020f141c[];
extern Script::OpcodeLookupEntry data_020f1444[];
extern char data_020f13dc[];

// USA: LoadQuestRecords_020956b8
extern "C" ARM void LoadQuestRecords_020956b8(struct Struct_020956b8* questManager, SafeAllocator* allocator) {
    unsigned int fileSize;

    if (allocator == 0) {
        return;
    }

    BackgroundLoader::AddLockGlobal();
    void* fileData = LoadFileIntoMemory(gQuestRecordsPath_020f1474, g_fileScratchSpace, &fileSize);
    if (fileData != 0) {
        data_0210940c = 0;
        data_02109407 = 0;
        data_02109408 = 0;
        data_02109410 = allocator;
        data_02109406 = 0;
#if defined(jpn)
        *(short*)0x020f1524 = -1;
#else
        *(short*)0x020f13d8 = -1;
#endif
        questManager->pQuestRecords_a0_ = 0;
        data_02109404 = 0;
        Script runner;
        runner.Initialize();
        runner.SetOpcodeLookup(data_020f141c);
        runner.Load(fileData, fileSize);
        runner.Execute();
    }
    BackgroundLoader::RemoveLockGlobal();
}

// USA: RunQuestCancelScript_0209576c
extern "C" ARM void RunQuestCancelScript_0209576c(Struct_020956b8* questManager, SafeAllocator* allocator,
                                 const void* fileData, unsigned int fileSize, unsigned char isAllQuestsIncluded) {
    if (allocator != NULL && fileData != NULL && fileSize != 0) {
        data_02109410 = allocator;
        questManager->pCancelRecords_a4_ = NULL;
        data_02109404 = isAllQuestsIncluded;
        data_02109406 = 0;
        data_020f13d8 = -1;
        Script runner;
        runner.Initialize();
        runner.SetOpcodeLookup(data_020f1444);
        runner.Load(fileData, fileSize);
        runner.Execute();
    }
}

// USA: CountQuestMessages_020957f4
extern "C" ARM int CountQuestMessages_020957f4(void* questManager, struct Struct_02013fb4* fileData, int fileSize) {
    char runner[0x430];

    data_0210940a = 0;
    data_02109405 = 1;
    data_02109406 = 0;
    data_020f13d8 = -1;

    ((Script*)((struct Struct_0201f040*)runner))->Initialize();
    ((Script*)runner)->SetOpcodeLookup((Script::OpcodeLookupEntry*)data_020f13dc);
    ((Script*)((struct Struct_0201f040_2*)runner))->Load(fileData, fileSize);
    ((Script*)((struct Struct_0201f040_3*)runner))->Execute();

    return data_0210940a;
}
