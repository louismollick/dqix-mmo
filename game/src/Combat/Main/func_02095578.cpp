#include <globaldefs.h>

#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "std_library_functions.h"

struct Struct_02095578;
struct Struct_02013fb4;
extern "C" ARM void RunZoneQuestScript_0209562c(struct Struct_02095578* questManager, int allocator,
    struct Struct_02013fb4* fileData, int fileSize, unsigned short zoneId, int storyChapter, int storyStep);

extern "C" void* GetZone3D_02012fe4();
extern "C" int GetStoryChapter_0201079c(char* gameState);
extern "C" int GetStoryStep_020107d0(char* gameState);
extern int gQuestRecordsPath_020f1474;
extern char data_02109418[] __attribute__((aligned(4)));

struct Struct_02095578_2 {
    char unknown_0_[0x164 - sizeof(SafeAllocator)];
    SafeAllocator unknown_150_[2];
    SafeAllocator* inline_02095578(int arg0) { return &unknown_150_[arg0]; }
};

// USA: LoadZoneQuestRecords_02095578
extern "C" ARM int LoadZoneQuestRecords_02095578(void) {
    char path[0x40];
    unsigned int fileSize;
    GameState* gameState;
    void* zone;
    struct Struct_02095578* questManager;
    GameResources* resources;
    SafeAllocator* allocator;
    unsigned short zoneId;
    int storyChapter;
    int storyStep;
    void* fileData;

    gameState = GameState::GetInstance();
    zone = GetZone3D_02012fe4();
    questManager = (struct Struct_02095578*)&data_02109418;
    resources = GetGameResources();
    (int)BackgroundLoader::GetInstance();
    allocator = ((Struct_02095578_2*)resources)->inline_02095578(1);
    zoneId = *(unsigned short*)zone;
    storyChapter = GetStoryChapter_0201079c((char*)gameState);
    storyStep = GetStoryStep_020107d0((char*)gameState);
    BackgroundLoader::AddLockGlobal();
    sprintf(path, (const char*)&gQuestRecordsPath_020f1474);
    fileData = LoadFileIntoMemory(path, g_fileScratchSpace, &fileSize);
    if (fileData != NULL) {
        RunZoneQuestScript_0209562c(questManager, (int)allocator, (struct Struct_02013fb4*)fileData, fileSize, zoneId, storyChapter, storyStep);
    }
    BackgroundLoader::RemoveLockGlobal();
    return fileData == NULL ? 0 : 1;
}
