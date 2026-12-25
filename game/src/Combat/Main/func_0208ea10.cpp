#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/Script.h"

#if defined(jpn)
enum { Enum_0208ea10_23770 = 0x5a7a, Enum_0208ea10_23772 = 0x5a7c };
#else
enum { Enum_0208ea10_23770 = 0x5cda, Enum_0208ea10_23772 = 0x5cdc };
#endif

struct Struct_0208e9f4;
extern "C" void ResetFieldItemSpotMarkers_0208e9f4(struct Struct_0208e9f4*);

extern "C" void SetFieldItemSpotSetIndex_020120d4(unsigned char* gameState, unsigned char spotSetIndex);
extern "C" void func_0208ec04(struct Struct_0208e9f4*);
extern "C" void* GetFieldItemSpots_0208e0a8(void);
extern "C" int rand(void);

struct Struct_0208ea10_2;

extern "C" void __clear(void*, int);
extern "C" int sprintf(char*, const char*, ...);

extern int data_020f1308;
extern char gFieldItemArchivePath_020f1330[];
extern char gFieldItemRespawnSettingsFileName_020f134a[];
extern char gFieldItemFileNameFormat_020f1356[];

struct Struct_0208ea10_3 {
    unsigned int respawnCountdown_0_0_ : 9;
    unsigned int positionCount_1_1_ : 4;
    unsigned int minItemCount_1_5_ : 4;
    unsigned int unknown_2_1_ : 8;
    unsigned int respawnPeriod_3_1_ : 4;
    unsigned int condition_3_5_ : 2;
    unsigned int isSetUp_3_7_ : 1;
};

struct Struct_0208ea10 {
    union {
        unsigned int unknown_0_;
        struct Struct_0208ea10_3 unknown1_0_;
    } spotRecord_0_;
};

// USA: InitFieldItemSpots_0208ea10
extern "C" ARM void InitFieldItemSpots_0208ea10(void* itemSpotMarkers, int arg1) {
    char respawnSettingsScript[0x430];
    char itemSpotsScript[0x430];
    char spotFileName[0x40];
    unsigned int fileSize;
    unsigned int entrySize;
    const void* entryFile;

    unsigned char* gameState = (unsigned char*)GameState::GetInstance();

    if (gameState[Enum_0208ea10_23770] == 8) {
        ResetFieldItemSpotMarkers_0208e9f4((struct Struct_0208e9f4*)itemSpotMarkers);
        SetFieldItemSpotSetIndex_020120d4(gameState, rand() % 8);
    } else {
        func_0208ec04((struct Struct_0208e9f4*)itemSpotMarkers);
        return;
    }

    BackgroundLoader::AddLockGlobal();
    __clear(spotFileName, 0x40);
    fileSize = 0;

    if (LoadFileIntoMemory(gFieldItemArchivePath_020f1330, g_fileScratchSpace, &fileSize) != 0) {
        if (GetFileInNarc(g_fileScratchSpace, gFieldItemRespawnSettingsFileName_020f134a, &entryFile, &entrySize, 0) != 0) {
            ((Script*)((struct Struct_0208ea10_2*)respawnSettingsScript))->Initialize();
            ((Script*)((struct Struct_0208ea10_2*)respawnSettingsScript))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f1308);
            ((Script*)((struct Struct_0208ea10_2*)respawnSettingsScript))->Load(entryFile, entrySize);
            ((Script*)((struct Struct_0208ea10_2*)respawnSettingsScript))->Execute();
            ((unsigned char*)GetFieldItemSpots_0208e0a8())[0xa] = 1;
        }

        int i;
        for (i = 1; i <= 0x3f; i++) {
            sprintf(spotFileName, gFieldItemFileNameFormat_020f1356, i);
            fileSize = 0;
            if (GetFileInNarc(g_fileScratchSpace, spotFileName, &entryFile, &entrySize, 0) != 0) {
                ((Script*)((struct Struct_0208ea10_2*)itemSpotsScript))->Initialize();
                ((Script*)((struct Struct_0208ea10_2*)itemSpotsScript))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f1308);
                ((Script*)((struct Struct_0208ea10_2*)itemSpotsScript))->Load(entryFile, entrySize);
                ((Script*)((struct Struct_0208ea10_2*)itemSpotsScript))->Execute();
            }
        }

        int j;
        for (j = 0; j < 2; j++) {
            struct Struct_0208ea10* itemSpot = &((struct Struct_0208ea10*)(gameState + Enum_0208ea10_23772))[j + 0x62];
            itemSpot->spotRecord_0_.unknown1_0_.isSetUp_3_7_ = 1;
            itemSpot->spotRecord_0_.unknown1_0_.respawnPeriod_3_1_ = 2;
            itemSpot->spotRecord_0_.unknown1_0_.positionCount_1_1_ = 1;
            itemSpot->spotRecord_0_.unknown1_0_.minItemCount_1_5_ = 1;
            itemSpot->spotRecord_0_.unknown1_0_.condition_3_5_ = 1;
            itemSpot->spotRecord_0_.unknown1_0_.respawnCountdown_0_0_ = 0;
            itemSpot->spotRecord_0_.unknown_0_ &= 0xfe01ffff;
        }
    }

    BackgroundLoader::RemoveLockGlobal();
}
