#include <globaldefs.h>
#include "std_library_functions.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/Script.h"

#if defined(jpn)
#define data_020f1278 data_020f1348
#define data_020f1290 data_020f1360
#endif

extern "C" void __clear(void* arg0, int arg1);

extern char gGuardianFountainZoneName_020f12b8[];
extern char gGuardianFountainItemSpotsScriptPath_020f12bf[];
extern char gFieldItemFileNameFormat_020f12d3[];
extern char gFieldItemArchivePath_020f12e1[];
extern char gFieldItemRespawnSettingsFileName_020f12fb[];
extern Script::OpcodeLookupEntry data_020f1278[];
extern Script::OpcodeLookupEntry data_020f1290[];

struct Struct_0208e4f8 {
    char unknown_0_[4];
    int unknown_4_;
    short unknown_8_;
    unsigned char unknown_a_;
};

extern "C" void func_0208e4f8(struct Struct_0208e4f8*);

// USA: LoadFieldItemSpots_0208e520
extern "C" ARM void LoadFieldItemSpots_0208e520(struct Struct_0208e4f8* itemSpots, char* mapShortName) {
    char spotFileName[0x40];
    unsigned int fileSize;
    char mapPrefix[4];
    unsigned int entrySize;
    const void* entryFile;

    if (BackgroundLoader::GetInstance()->GetNumQueuedTasks() > 0) {
        return;
    }
    BackgroundLoader::AddLockGlobal();
    fileSize = 0;
    if (memcmp(mapShortName, gGuardianFountainZoneName_020f12b8, 6) == 0 && memcmp(mapShortName, itemSpots->unknown_0_, 3) != 0 &&
        LoadFileIntoMemory(gGuardianFountainItemSpotsScriptPath_020f12bf, g_fileScratchSpace, &fileSize)) {
        func_0208e4f8(itemSpots);
        Script guardianFountainScript;
        guardianFountainScript.Initialize();
        guardianFountainScript.SetOpcodeLookup(data_020f1278);
        guardianFountainScript.Load(g_fileScratchSpace, fileSize);
        guardianFountainScript.Execute();
        strncpy(itemSpots->unknown_0_, mapShortName, 3);
    }
    if (mapShortName[0] != 'F') {
        BackgroundLoader::RemoveLockGlobal();
        return;
    }
    if (memcmp(mapShortName, itemSpots->unknown_0_, 3) == 0) {
        BackgroundLoader::RemoveLockGlobal();
        return;
    }
    __clear(mapPrefix, 4);
    strncpy(mapPrefix, mapShortName, 3);
    __clear(spotFileName, 0x40);
    sprintf(spotFileName, gFieldItemFileNameFormat_020f12d3, mapPrefix);
    if (LoadFileIntoMemory(gFieldItemArchivePath_020f12e1, g_fileScratchSpace, &fileSize)) {
        if (itemSpots->unknown_a_ == 0 && GetFileInNarc(g_fileScratchSpace, gFieldItemRespawnSettingsFileName_020f12fb, &entryFile, &entrySize, 0)) {
            Script respawnSettingsScript;
            respawnSettingsScript.Initialize();
            respawnSettingsScript.SetOpcodeLookup(data_020f1290);
            respawnSettingsScript.Load(entryFile, entrySize);
            respawnSettingsScript.Execute();
            itemSpots->unknown_a_ = 1;
        }
        func_0208e4f8(itemSpots);
        if (GetFileInNarc(g_fileScratchSpace, spotFileName, &entryFile, &entrySize, 0)) {
            Script itemSpotsScript;
            itemSpotsScript.Initialize();
            itemSpotsScript.SetOpcodeLookup(data_020f1290);
            itemSpotsScript.Load(entryFile, entrySize);
            itemSpotsScript.Execute();
        }
        strcpy(itemSpots->unknown_0_, mapPrefix);
    }
    BackgroundLoader::RemoveLockGlobal();
}
