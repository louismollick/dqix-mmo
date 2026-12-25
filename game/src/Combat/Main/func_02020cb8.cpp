#include "host.h"
#include <globaldefs.h>
#include "Combat/MapDisplay.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

struct Struct_020534ac;

struct PacEntry_02020cb8_4;

struct PacEntry_02020aec;

struct BGLayer_02020cb8;



struct BGLayer_02020cb8_5;


struct BGLayer_02020cb8_6;

struct BGScreenBlock_02020cb8_7;
typedef void (*Type_02020cb8)(void*, int, int);

struct BGLayer_02020cb8_2;

struct BGLayer_02020cb8_3;

// USA: UploadTreasureMapBG_02020cb8
extern "C" ARM void UploadTreasureMapBG_02020cb8(void* subScreenDisplay, Type_02020aec taskId) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    void* fileData = 0;
    unsigned int fileSize = 0;
    void* innerFileName;
    void* innerFiles[3];
    int innerFileSizes[3];
    BGLayer_02020cb8 bgLayer;
    unsigned char screenSprite[0x10];

    loader->GetLoadedFileByID(
        *taskId
, &fileData, &fileSize);
    int fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)fileData));
    for (int i = 0; i < fileCount; i++) {
        innerFiles[i] = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)fileData), i, (const char**)(&innerFileName), (unsigned int*)(&innerFileSizes[i]));
    }

    ((BGLayer*)((struct BGLayer_02020cb8*)&bgLayer))->Reset();
    bgLayer.isSubScreen_1c_0_ = 1;
    bgLayer.bgIndex_1c_4_ = 1;
    ((BGLayer*)(&bgLayer))->SetPriority(3);
    ((BGLayer*)((unsigned char*)&bgLayer))->ConfigureTextMode(0);
    ((BGLayer*)((struct BGLayer_02020cb8_5*)&bgLayer))->SetOffset(0, 0);

    bgLayer.unknown_0_ = 0x6000;
    bgLayer.palettesInUse_e_ = 0xfffe;
    unsigned short* screenEntries = (unsigned short*)((char*)innerFiles[2] + 0x10);
    for (int row = 0; row < 24; ++row) {
        unsigned short* entries = screenEntries + row * 32;
        host_map_row(entries, entries, 64, 0x300);
    }
    for (int i = 0; i < 0x300; i++) {
        screenEntries[i] = screenEntries[i] + 0x300;
    }

    for (int i = 0; i < 2; i++) {
        ((BGLayer*)(&bgLayer))->ProcessGraphicsFileMetadata((const void*)((char*)innerFiles[i]));
        ((BGLayer*)((struct BGLayer_02020cb8_6*)&bgLayer))->StageGraphicsFileBuffer((const void*)((char*)innerFiles[i]));
    }

    ((BGLayer::Sprite*)((struct BGScreenBlock_02020cb8_7*)screenSprite))->Reset();
    ((BGLayer::Sprite*)(screenSprite))->GetLengthAndClearCache((const void*)(innerFiles[2]));
    Type_02020cb8 screenVRAMLoadProc = (Type_02020cb8)((int)GetScreenVRAMLoadProc(1, 1));
    ((BGLayer::Sprite*)(screenSprite))->StageBNSC((void (*)(const void*, unsigned int, unsigned int))(screenVRAMLoadProc), (const void*)((unsigned char*)innerFiles[2]));
    ((BGLayer::Sprite*)((struct BGScreenBlock_02020cb8_7*)screenSprite))->MaybeDestroy();

    ((BGLayer*)((struct BGLayer_02020cb8_2*)&bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
    ((BGLayer*)((struct BGLayer_02020cb8_3*)&bgLayer))->MaybeDestroy();

    BackgroundLoader* taskLoader = BackgroundLoader::GetInstance();
    taskLoader->RemoveTask(
        *taskId
);
    *taskId = -1;
}
